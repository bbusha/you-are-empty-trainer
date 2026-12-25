------------------------------------------------------------------------
-- TRAINER v1  (You Are Empty Absolute Edition)
-- LuaPlus dialect: CRLF files, no '% ' anywhere, no '#', table.getn,
-- no varargs, no select/os/gmatch.
--
-- Architecture:
--   SV state = cheats (god / ammo / easykill / speed / giveall / killall)
--   CL state = menu rendering into the native hud tree (HudText nodes)
--   Transport = cvars flipped by key binds (startup_autorun.cmd);
--              both states poll get_var, so cvars are the single
--              source of truth for cheat state.
--   Binds: F1 menu(dt_draw)      F2 god(dbg_save_test)
--          F3 ammo(dbg_next_levels_test)  F4 easykill(cm_of_write)
--          F5 speed(g_increased_molotov_distance)
--          F7 killall(rpl_write)   F8 giveall(ui_reduced_camera_bob)
--          (F6 = app_quicksave, F9/F10/F12 = engine binds)
--   Class tables are flat-merged copies (utils.inherit), so wrappers are
--   installed by scanning _G for every class table, not just bases.
------------------------------------------------------------------------

trainer_cvar_menu   = "dt_draw";
trainer_cvar_god    = "dbg_save_test";
trainer_cvar_ammo   = "dt_dist_scale";
trainer_cvar_easy   = "cm_of_write";
trainer_cvar_speed  = "g_increased_molotov_distance";
trainer_cvar_give   = "ui_reduced_camera_bob";
trainer_cvar_kill   = "rpl_write";
trainer_cvar_sprint = "g_sprinting_enabled";
trainer_cvar_freeze = "ai_disable";

trainer_speed_props = {
    "run_forward_speed", "run_backward_speed", "run_strafe_speed",
    "walk_forward_speed", "walk_backward_speed", "walk_strafe_speed",
};

function trainer_on(cvar)
    return engine.get_var(cvar) ~= 0;
end

function trainer_refill_clip(self)
    if self.m_clip_size ~= nil and self.set_property_value_by_name ~= nil then
        self:set_property_value_by_name("loaded_ammo", self.m_clip_size);
    end
end

------------------------------------------------------------------------
-- SV: scan _G for class tables and wrap their methods
-- (class tables carry no class_name; use method markers instead)
------------------------------------------------------------------------
trainer_sv_classes = 0;
trainer_enemies = {};

-- weapon entity names for GIVE ALL
trainer_weapon_names = {
    "weapon_spanner", "weapon_mauzer", "weapon_obrez", "weapon_machinegun",
    "weapon_nailgun", "weapon_rifle", "weapon_rifle_sniper",
    "weapon_grenade", "weapon_thunder", "weapon_maxim", "weapon_bottle",
};

for kname, kval in _G do
    if type(kval) == "table" then
        -- weapons: keep clips full while the ammo cheat is on
        if type(kval.event_lever1_down) == "function"
            and type(kval.on_update) == "function" then
            local orig_w = kval.on_update;
            kval.on_update = function(self, dt)
                local r = orig_w(self, dt);
                if trainer_on(trainer_cvar_ammo) then
                    trainer_refill_clip(self);
                end
                return r;
            end
            trainer_sv_classes = trainer_sv_classes + 1;
        end
        -- actors (except player): easy-kill damage scale + registry
        if type(kval.on_damage) == "function"
            and type(kval.get_max_health) == "function"
            and kval ~= sv_actor_player then
            local orig_d = kval.on_damage;
            kval.on_damage = function(self, damage, dtype, who)
                if trainer_on(trainer_cvar_easy) then
                    damage = damage * 4;
                end
                return orig_d(self, damage, dtype, who);
            end
            local orig_i = kval.on_init;
            if type(orig_i) == "function" then
                kval.on_init = function(self, data_reader)
                    local r = orig_i(self, data_reader);
                    table.insert(trainer_enemies, self);
                    return r;
                end
            end
            trainer_sv_classes = trainer_sv_classes + 1;
        end
    end
end

------------------------------------------------------------------------
-- SV: player wrapper (god mode + speed scaling)
------------------------------------------------------------------------
if sv_actor_player then
    local orig_player_on_update = sv_actor_player.on_update;
    trainer_sv_speed_base = nil;
    trainer_sv_speed_on = nil;

    function sv_actor_player.on_update(self, dt)
        -- GOD: keep health topped up
        if trainer_on(trainer_cvar_god) then
            local mx = self:get_max_health();
            local cur = self:get_health();
            if cur < mx then
                self:add_health(mx - cur);
            end
        end
        -- SPEED: scale movement properties once per toggle
        local spd_on = trainer_on(trainer_cvar_speed);
        if spd_on ~= trainer_sv_speed_on then
            trainer_sv_speed_on = spd_on;
            if trainer_sv_speed_base == nil then
                trainer_sv_speed_base = {};
            end
            for i = 1, table.getn(trainer_speed_props) do
                local pname = trainer_speed_props[i];
                local prop = self:get_property_by_name(pname);
                if prop ~= nil then
                    if trainer_sv_speed_base[pname] == nil then
                        trainer_sv_speed_base[pname] =
                            self:get_property_value(prop);
                    end
                    local target = trainer_sv_speed_base[pname];
                    if spd_on then
                        target = target * 2;
                    end
                    self:set_property_value(prop, target);
                end
            end
        end
        return orig_player_on_update(self, dt);
    end
end

------------------------------------------------------------------------
-- SV: action keys (give all weapons / kill all) via cvar edges
------------------------------------------------------------------------
if sv_actor_player then
    local orig_player_on_update2 = sv_actor_player.on_update;

    function sv_actor_player.on_update(self, dt)
        local give_now = trainer_on(trainer_cvar_give);
        if give_now and trainer_sv_last_give == 0 then
            trainer_sv_last_give = 1;
            for i = 1, table.getn(trainer_weapon_names) do
                local ent = engine.spawn_entity(trainer_weapon_names[i]);
                if ent ~= nil then
                    engine.add_entity_to_world(ent);
                    trainer_refill_clip(ent);
                    self:add_to_inventory(ent);
                end
            end
            console.print("[TRAINER:sv] give-all executed");
            engine.set_var(trainer_cvar_give, 0);
        end
        if not give_now then
            trainer_sv_last_give = 0;
        end

        local kill_now = trainer_on(trainer_cvar_kill);
        if kill_now and trainer_sv_last_kill == 0 then
            trainer_sv_last_kill = 1;
            local killed = 0;
            for i = 1, table.getn(trainer_enemies) do
                local e = trainer_enemies[i];
                if e ~= nil and e.on_damage ~= nil then
                    e:on_damage(99999, 0, 0);
                    killed = killed + 1;
                end
            end
            console.print("[TRAINER:sv] kill-all executed on " .. killed);
            engine.set_var(trainer_cvar_kill, 0);
        end
        if not kill_now then
            trainer_sv_last_kill = 0;
        end

        return orig_player_on_update2(self, dt);
    end
end

------------------------------------------------------------------------
-- SV: death breadcrumbs (diagnose session ends)
------------------------------------------------------------------------
if sv_actor_player and sv_actor_player.on_death then
    local orig_player_on_death = sv_actor_player.on_death;
    function sv_actor_player.on_death(self)
        console.print("[TRAINER:sv] player on_death");
        return orig_player_on_death(self);
    end
end

------------------------------------------------------------------------
-- CL: menu rendering into the native hud tree
------------------------------------------------------------------------
trainer_cl_menu_nodes = nil;
trainer_cl_hud_ref = nil;
trainer_cl_lines = 12;

function trainer_cl_build_nodes(self)
    -- drop old trainer nodes, keep game nodes in order
    local n = 1;
    while type(hud[n]) == "table" do
        n = n + 1;
    end
    local j = 1;
    while j <= n do
        local node = hud[j];
        local nm = node ~= nil and node.name or nil;
        if type(nm) == "string"
            and string.find(nm, "trainer_menu_line", 1, true) then
            for k = j, n - 1 do
                hud[k] = hud[k + 1];
            end
            hud[n] = nil;
            n = n - 1;
        else
            j = j + 1;
        end
    end
    -- append fresh trainer nodes
    local nodes = {};
    for jj = 1, trainer_cl_lines do
        local node = {
            class_name = "HudText",
            name = "trainer_menu_line" .. jj,
            text = "",
            fade_in = 0,
            fade_out = 0,
            fonts = { FNT_NAME_DEFAULT = "courier", },
            materials = {},
            pos = { 40, 40 + (jj - 1) * 36, },
            size = { 700, 32, },
        };
        hud[n + jj] = node;
        table.insert(nodes, node);
    end
    trainer_cl_menu_nodes = nodes;
    trainer_cl_hud_ref = hud;
end

-- build at include time: the native hud tree is created from the lua
-- hud table at session start, so the nodes must exist BEFORE frame 1
if hud ~= nil then
    trainer_cl_build_nodes(nil);
end

function trainer_cl_yn(cvar)
    if trainer_on(cvar) then return "ON"; else return "OFF"; end
end

function trainer_cl_hp(self)
    if self.get_health ~= nil and self.get_max_health ~= nil then
        return tostring(self:get_health()) .. "/"
            .. tostring(self:get_max_health());
    end
    return "?";
end

if cl_actor_player then
    -- rebuild menu nodes whenever a new session starts
    local orig_cl_on_init = cl_actor_player.on_init;
    if orig_cl_on_init then
        function cl_actor_player.on_init(self)
            if hud ~= nil then
                trainer_cl_build_nodes(self);
            end
            return orig_cl_on_init(self);
        end
    end
    local orig_cl_on_update = cl_actor_player.on_update;
    if orig_cl_on_update then
        function cl_actor_player.on_update(self, dt)
            -- rebuild menu nodes when the native hud table is replaced
            if trainer_cl_hud_ref ~= hud then
                trainer_cl_build_nodes(self);
            end

            -- publish hp/maxhp into the two unused float cvars so the
            -- native overlay (msc_change / env_change) can read them
            -- without touching the Lua state from its own thread
            if self.get_health ~= nil and self.get_max_health ~= nil then
                local hp = self:get_health();
                local mh = self:get_max_health();
                if hp ~= trainer_pub_hp then
                    trainer_pub_hp = hp;
                    engine.set_var("msc_change", hp);
                end
                if mh ~= trainer_pub_mh then
                    trainer_pub_mh = mh;
                    engine.set_var("env_change", mh);
                end
            end

            local nodes = trainer_cl_menu_nodes;
            if nodes == nil then
                return orig_cl_on_update(self, dt);
            end
            local open = trainer_on(trainer_cvar_menu);
            if not open then
                for j = 1, trainer_cl_lines do
                    if nodes[j].text ~= "" then
                        nodes[j].text = "";
                    end
                end
                return orig_cl_on_update(self, dt);
            end
            local lines = {
                "======== TRAINER ========",
                "F1 menu    F2 god",
                "F3 ammo     F4 easykill",
                "F5 speed    F7 killall",
                "F8 giveall",
                "GOD      : " .. trainer_cl_yn(trainer_cvar_god),
                "AMMO     : " .. trainer_cl_yn(trainer_cvar_ammo),
                "EASYKILL : " .. trainer_cl_yn(trainer_cvar_easy),
                "SPEED    : " .. trainer_cl_yn(trainer_cvar_speed),
                "SPRINT   : " .. trainer_cl_yn(trainer_cvar_sprint),
                "FREEZE   : " .. trainer_cl_yn(trainer_cvar_freeze),
                "health " .. trainer_cl_hp(self),
            };
            for j = 1, trainer_cl_lines do
                nodes[j].text = lines[j];
            end
            return orig_cl_on_update(self, dt);
        end
    end
end