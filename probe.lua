------------------------------------------------------------------------
-- TRAINER PROBE v7 (temporary diagnostics)
-- v6 answers: binds fire commands (F1 toggle -> "variable not found");
-- process_command = whole-string command lookup (single-word cmds only);
-- hud is a native per-session global table (rebuilt per session).
-- v7: live-session hud injection + text mutation render test,
-- CL/SV engine API dump, show_msg_string existence, F1-F4 cvar bind test.
-- NOTE: files MUST be CRLF. No '% ' (percent+space) anywhere!
------------------------------------------------------------------------

-- helper: chunked print of a sorted name list
function trainer_print_names(tag, names, prefix)
    table.sort(names);
    local n = table.getn(names);
    console.print("[TRAINER:" .. tag .. "] (" .. n .. ")");
    local per = 6;
    for i = 1, n, per do
        local stop = i + per - 1;
        if stop > n then stop = n; end
        local line = "";
        for j = i, stop do
            if j > i then line = line .. ", "; end
            line = line .. names[j];
        end
        console.print("[TRAINER:" .. tag .. "]   " .. prefix .. line);
    end
end

------------------------------------------------------------------------
-- CL: hud injection + mutation render test + API dump
------------------------------------------------------------------------
trainer_cl_frames = 0;
trainer_hud_ref = nil;
trainer_hud_replaced = false;
trainer_menu_node = nil;

if cl_actor_player then
    local orig_cl_on_update = cl_actor_player.on_update;
    if orig_cl_on_update then
        function cl_actor_player.on_update(self, dt)
            trainer_cl_frames = trainer_cl_frames + 1;

            if trainer_cl_frames == 1 then
                console.print("[TRAINER:cl] v7 start");
                trainer_hud_ref = hud;
                local i = 1;
                while type(hud[i]) == "table" do
                    console.print("[TRAINER:cl] hud[" .. i .. "] "
                        .. tostring(hud[i].name));
                    i = i + 1;
                end
                local names = {};
                for k, v in pairs(engine) do
                    table.insert(names, tostring(k));
                end
                trainer_print_names("cl_api", names, "");
                console.print("[TRAINER:cl] show_msg_string type: "
                    .. type(engine.show_msg_string));
                if engine.show_msg_string then
                    console.print("[TRAINER:cl] show_msg_string call: "
                        .. tostring(pcall(engine.show_msg_string,
                            "TRAINER SHOW MSG")));
                end
                -- inject a fresh HudText node into the CURRENT hud table
                local node = {
                    class_name = "HudText",
                    name = "trainer_menu",
                    text = "TRAINER MENU LIVE",
                    fade_in = 0,
                    fade_out = 0,
                    fonts = { FNT_NAME_DEFAULT = "courier", },
                    materials = {},
                    pos = { 200, 300, },
                    size = { 624, 400, },
                };
                hud[i] = node;
                trainer_menu_node = node;
                console.print("[TRAINER:cl] injected at hud[" .. i .. "]");
                -- mutate the game's own msg_string node
                for j = 1, i do
                    if hud[j].name == "msg_string" then
                        hud[j].text = "TRAINER MUTATED MSG";
                        console.print("[TRAINER:cl] msg_string mutated at pos "
                            .. tostring(hud[j].pos[1]) .. ","
                            .. tostring(hud[j].pos[2]));
                    end
                end
            end

            -- detect native per-session hud table rebuilds
            if trainer_hud_ref and hud ~= trainer_hud_ref
                and not trainer_hud_replaced then
                trainer_hud_replaced = true;
                console.print("[TRAINER:cl] HUD TABLE REPLACED (new session)");
            end

            -- live text mutation: user should SEE these on screen
            if trainer_menu_node then
                if trainer_cl_frames == 120 then
                    trainer_menu_node.text = "TRAINER TICK 120";
                    console.print("[TRAINER:cl] tick120");
                elseif trainer_cl_frames == 300 then
                    trainer_menu_node.text = "TRAINER TICK 300";
                    console.print("[TRAINER:cl] tick300");
                elseif trainer_cl_frames == 600 then
                    trainer_menu_node.text = "TRAINER TICK 600";
                    console.print("[TRAINER:cl] tick600");
                end
            end

            return orig_cl_on_update(self, dt);
        end
    end
end

------------------------------------------------------------------------
-- SV: API dump + F1-F4 cvar bind change detection
------------------------------------------------------------------------
trainer_sv_frames = 0;
trainer_bind_names = {
    "dt_draw", "dbg_save_test", "dbg_next_levels_test", "cm_of_write",
};
trainer_bind_last = {};

if sv_actor_player then
    local orig_on_update = sv_actor_player.on_update;

    function sv_actor_player.on_update(self, dt)
        trainer_sv_frames = trainer_sv_frames + 1;
        if trainer_sv_frames == 1 then
            console.print("[TRAINER:sv] v7 start");
            local names = {};
            for k, v in pairs(engine) do
                table.insert(names, tostring(k));
            end
            trainer_print_names("sv_api", names, "");
        end
        for i = 1, 4 do
            local cname = trainer_bind_names[i];
            local val = engine.get_var(cname);
            if trainer_bind_last[i] == nil then
                trainer_bind_last[i] = val;
            elseif trainer_bind_last[i] ~= val then
                console.print("[TRAINER:sv] cvar " .. cname .. " changed: "
                    .. tostring(trainer_bind_last[i]) .. " -> "
                    .. tostring(val));
                trainer_bind_last[i] = val;
            end
        end
        return orig_on_update(self, dt);
    end
end