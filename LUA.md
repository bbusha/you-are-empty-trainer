# Lua inventory (full script tree)

Generated from `gameres\scripts\**.lua`. Dialect = LuaPlus Lua 5.0.1:
no `#` operator, no `%` modulo (`% ` + space eats the line), no varargs
expression, no `select`/`os`/`string.gmatch|match|reverse`.
Classes are flat-merged tables via `utils.inherit` (see engine/utils.lua).

## engine\game_init.lua

### global assignments (3)
- global `ATTACK_DISTANT`
- global `ATTACK_JUMP`
- global `ATTACK_MELEE`

## engine\model_params.lua

### global assignments (1)
- global `model_params`

## engine\prototypes\actors\actor_basic.lua

### classes
- class `sv_actor_basic`
- class `cl_actor_basic`

### functions
- `actor_basic:prepare_visual_state_info()`
- `actor_basic:register_properties(prop_registry)`
- `actor_basic:on_init()`
- `actor_basic:is_player_controlled()`
- `actor_basic:is_sitting()`
- `sv_actor_basic:register_properties(prop_registry)`
- `sv_actor_basic:is_dead()`
- `sv_actor_basic:set_guard(sender, activator, input_data)`
- `sv_actor_basic:reset_guard(sender, activator, input_data)`
- `sv_actor_basic:set_attack_type(sender, activator, input_data)`
- `sv_actor_basic:in_set_enemy(sender, activator, input_data)`
- `sv_actor_basic:ignore_enemies(sender, activator, input_data)`
- `sv_actor_basic:block_carrier_movement(is_true)`
- `sv_actor_basic:block_carrier_turn(is_true)`
- `sv_actor_basic:stop_movement()`
- `sv_actor_basic:begin_attack()`
- `sv_actor_basic:end_attack()`
- `sv_actor_basic:halt_attack()`
- `sv_actor_basic:is_attack_began()`
- `sv_actor_basic:add_hitboxes_info()`
- `sv_actor_basic:add_odd_ragdolls()`
- `sv_actor_basic:on_init()`
- `sv_actor_basic:step_callback(marker_name, data)`
- `sv_actor_basic:on_load_state(dreader)`
- `sv_actor_basic:on_save_state(dwriter)`
- `sv_actor_basic:post_load_init()`
- `sv_actor_basic:get_walk_forward_speed()`
- `sv_actor_basic:get_run_forward_speed()`
- `sv_actor_basic:set_idle(idle_name, time)`
- `sv_actor_basic:make_transition(anim_name, next_state, callback, brute_transition)`
- `sv_actor_basic:make_transition_without_fsm(anim_name, next_state, callback)`
- `sv_actor_basic:transition_end()`
- `sv_actor_basic:set_animation_end_callback(anim_idx, callback_func)`
- `sv_actor_basic:reset_animation_end_callback()`
- `sv_actor_basic:on_animation_end(anim_idx)`
- `sv_actor_basic:init_attacks()`
- `sv_actor_basic:init_inventory()`
- `sv_actor_basic:init_ragdoll_bomb(dreader)`
- `sv_actor_basic:explode_ragdoll_bomb()`
- `sv_actor_basic:remove_ragdoll_bomb()`
- `sv_actor_basic:on_event(event_id, event)`
- `sv_actor_basic:is_pain_allowed()`
- `sv_actor_basic:on_damage(damage, damage_type, who_id)`
- `sv_actor_basic:on_update(dt)`
- `sv_actor_basic:body_state_transition_end()`
- `sv_actor_basic:state_exists(state_name)`
- `sv_actor_basic:set_callback_on_visual_state(state_name, visual_idx, marker, callback_func, user_data)`
- `sv_actor_basic:load_shoot_effect(shoot_effect)`
- `sv_actor_basic:visualize_shoot_effect(effect_handle)`
- `sv_actor_basic:deactivate_shoot_effect(effect_handle)`
- `sv_actor_basic:perform_attack_trace(attack_info)`
- `sv_actor_basic:perform_attack_missile(attack_info)`
- `sv_actor_basic:death_end()`
- `sv_actor_basic:on_death(who_id)`
- `sv_actor_basic:on_shutdown()`
- `sv_actor_basic:activate_state_config(config_name)`
- `sv_actor_basic:restore_state_config()`
- `cl_actor_basic:register_properties(prop_registry)`
- `cl_actor_basic:on_init()`
- `cl_actor_basic:on_post_anims_init()`

### properties (35)
- property `allow_run`
- property `allowed_attacks`
- property `auto_fall_apart`
- property `block_movement`
- property `block_turn`
- property `carrier_freeze`
- property `custom_idle`
- property `custom_transition_to_alert`
- property `debris_model`
- property `debris_scattering`
- property `disallowed_attacks`
- property `effect`
- property `foots_angle`
- property `head_angle`
- property `init_object`
- property `is_dead`
- property `is_player_controlled`
- property `is_sitting`
- property `is_visible`
- property `model_name`
- property `radius`
- property `rag_doll_model`
- property `run_backward_speed`
- property `run_forward_speed`
- property `run_strafe_speed`
- property `seek_dist`
- property `shape`
- property `stop_during_transition_to_alert`
- property `torso_angle`
- property `turn_body_to_entity_with_id`
- property `turn_head_to_entity_with_id`
- property `visual_config`
- property `walk_backward_speed`
- property `walk_forward_speed`
- property `walk_strafe_speed`

### global assignments (28)
- global `actor_basic`
- global `ALLOW_TRANSITION_WITHOUT_ORIGINAL_STATE`
- global `ALLOW_TRANSITION`
- global `BODY_BONE_GROUP`
- global `IGNORE_TRANSITION`
- global `LEFT_SLOPE_BODY_STATE`
- global `LEGS_BONE_GROUP`
- global `NORMAL_BODY_STATE`
- global `RIGHT_SLOPE_BODY_STATE`
- global `SIT_BODY_STATE`
- global `snd_actor_alert`
- global `snd_actor_attack`
- global `snd_actor_common`
- global `snd_actor_death`
- global `SND_ACTOR_MAX_DIST`
- global `SND_ACTOR_MIN_DIST`
- global `snd_actor_pain`
- global `snd_actor_reload`
- global `SND_ACTOR_SHOT_MAX_DIST`
- global `SND_ACTOR_SHOT_MIN_DIST`
- global `SND_ACTOR_SHOT_VOL`
- global `snd_actor_shot`
- global `snd_actor_steps_run`
- global `snd_actor_steps_walk`
- global `SND_RESOURCE_STEPS`
- global `SND_RESOURCE_VOICE`
- global `SND_RESOURCE_WEAPON`
- global `TORSO_BONE_GROUP`

## engine\prototypes\actors\actor_basic_actions.lua

### functions
- `sv_actor_basic:action_move(id, input_params, output_params)`
- `sv_actor_basic:action_attack(id, input_params, output_params)`
- `sv_actor_basic:attack_primary(target_id)`
- `sv_actor_basic:attack_secondary(target_id)`
- `sv_actor_basic:action_alert(id, input_params, output_params)`
- `sv_actor_basic:transition_to_alert_begin()`
- `sv_actor_basic:transition_to_alert_end()`
- `sv_actor_basic:action_reload(id, input_params, output_params)`
- `sv_actor_basic:action_get_attack_params(id, input_params, output_params)`

## engine\prototypes\actors\actor_basic_bhv.lua

### functions
- `sv_actor_basic:reset_legs_state(strong_reset)`
- `sv_actor_basic:reset_body_state(strong_reset)`
- `sv_actor_basic:init_moving_states()`
- `sv_actor_basic:stay_to_sit_begin()`
- `sv_actor_basic:stay_to_sit_end()`
- `sv_actor_basic:sit_to_stay_begin()`
- `sv_actor_basic:sit_to_stay_end()`
- `sv_actor_basic:bhv_fall_update(dt, bhv_state, cur_state)`
- `sv_actor_basic:bhv_walk_update(dt, bhv_state, cur_state)`
- `sv_actor_basic:stand_idle_update(dt, cur_state)`
- `sv_actor_basic:bhv_stand_update(dt, bhv_state, cur_state)`
- `sv_actor_basic:bhv_movement_update(dt, bhv_state, cur_state)`
- `sv_actor_basic:on_bhv_land(cur_state)`
- `sv_actor_basic:on_bhv_state_change(bhv_state, bhv_prev_state)`
- `sv_actor_basic:on_bhv_update(dt, bhv_state, cur_state)`

### global assignments (3)
- global `BACKWARD`
- global `FORWARD`
- global `STRAFE`

## engine\prototypes\actors\actor_basic_states.lua

### functions
- `sv_actor_basic:visualize_state_legs(states_visual_info_table, state_name, visual_idx, transition_status)`
- `sv_actor_basic:visualize_state_torso(states_visual_info_table, state_name, visual_idx, transition_status)`
- `sv_actor_basic:on_enter_empty_body()`
- `sv_actor_basic:on_enter_empty_legs()`
- `sv_actor_basic:on_enter_idle()`
- `sv_actor_basic:on_update_idle()`
- `sv_actor_basic:on_enter_pain()`
- `sv_actor_basic:on_update_pain()`
- `sv_actor_basic:is_finished_pain()`
- `sv_actor_basic:on_enter_death()`
- `sv_actor_basic:on_update_death()`
- `sv_actor_basic:is_finished_death()`
- `sv_actor_basic:begin_walk(anim_length, anim_idx)`
- `sv_actor_basic:end_walk(anim_length, anim_idx)`
- `sv_actor_basic:set_legs_busy(is_busy)`
- `sv_actor_basic:is_legs_busy()`
- `sv_actor_basic:on_enter_forward_walk()`
- `sv_actor_basic:on_update_forward_walk()`
- `sv_actor_basic:on_exit_forward_walk()`
- `sv_actor_basic:on_enter_backward_walk()`
- `sv_actor_basic:on_update_backward_walk()`
- `sv_actor_basic:on_exit_backward_walk()`
- `sv_actor_basic:on_enter_strafe_left_walk()`
- `sv_actor_basic:on_update_strafe_left_walk()`
- `sv_actor_basic:on_exit_strafe_left_walk()`
- `sv_actor_basic:on_enter_strafe_right_walk()`
- `sv_actor_basic:on_update_strafe_right_walk()`
- `sv_actor_basic:on_exit_strafe_right_walk()`
- `sv_actor_basic:on_enter_forward_run()`
- `sv_actor_basic:on_update_forward_run()`
- `sv_actor_basic:on_exit_forward_run()`
- `sv_actor_basic:on_enter_backward_run()`
- `sv_actor_basic:on_update_backward_run()`
- `sv_actor_basic:on_exit_backward_run()`
- `sv_actor_basic:on_enter_strafe_left_run()`
- `sv_actor_basic:on_update_strafe_left_run()`
- `sv_actor_basic:on_exit_strafe_left_run()`
- `sv_actor_basic:on_enter_strafe_right_run()`
- `sv_actor_basic:on_update_strafe_right_run()`
- `sv_actor_basic:on_exit_strafe_right_run()`
- `sv_actor_basic:is_jumping()`
- `sv_actor_basic:begin_jump(fall_state, land_state)`
- `sv_actor_basic:finish_jump(fall_state, land_state)`
- `sv_actor_basic:on_enter_jump()`
- `sv_actor_basic:on_update_jump()`
- `sv_actor_basic:on_enter_fall()`
- `sv_actor_basic:on_update_fall()`
- `sv_actor_basic:on_enter_land()`
- `sv_actor_basic:on_update_land()`
- `sv_actor_basic:on_exit_land()`
- `sv_actor_basic:is_finished_land()`
- `sv_actor_basic:on_enter_attack()`
- `sv_actor_basic:on_update_attack()`
- `sv_actor_basic:on_exit_attack()`
- `sv_actor_basic:is_finished_attack()`
- `sv_actor_basic:on_enter_attack_anim()`
- `sv_actor_basic:on_update_attack_anim()`
- `sv_actor_basic:on_exit_attack_anim()`
- `sv_actor_basic:is_finished_attack_anim()`
- `sv_actor_basic:on_enter_attack_run()`
- `sv_actor_basic:on_update_attack_run()`
- `sv_actor_basic:on_exit_attack_run()`
- `sv_actor_basic:is_finished_attack_run()`
- `sv_actor_basic:on_enter_attack_jump()`
- `sv_actor_basic:on_update_attack_jump()`
- `sv_actor_basic:on_enter_attack_jump_fall()`
- `sv_actor_basic:on_update_attack_jump_fall()`
- `sv_actor_basic:on_enter_attack_jump_land()`
- `sv_actor_basic:on_update_attack_jump_land()`
- `sv_actor_basic:on_exit_attack_jump_land()`
- `sv_actor_basic:is_finished_attack_jump_land()`
- `sv_actor_basic:on_enter_attack_shot()`
- `sv_actor_basic:on_update_attack_shot()`
- `sv_actor_basic:on_exit_attack_shot()`
- `sv_actor_basic:is_finished_attack_shot()`
- `sv_actor_basic:on_enter_attack_shot_run()`
- `sv_actor_basic:on_update_attack_shot_run()`
- `sv_actor_basic:on_exit_attack_shot_run()`
- `sv_actor_basic:is_finished_attack_shot_run()`
- `sv_actor_basic:end_attack_burst()`
- `sv_actor_basic:on_enter_attack_shot_burst()`
- `sv_actor_basic:on_update_attack_shot_burst()`
- `sv_actor_basic:on_exit_attack_shot_burst()`
- `sv_actor_basic:is_finished_attack_attack_shot_burst()`
- `sv_actor_basic:on_enter_reload()`
- `sv_actor_basic:on_update_reload()`
- `sv_actor_basic:on_exit_reload()`
- `sv_actor_basic:is_finished_reload()`
- `sv_actor_basic:on_enter_transition()`
- `sv_actor_basic:on_update_transition()`
- `sv_actor_basic:on_exit_transition()`
- `sv_actor_basic:is_finished_transition()`

## engine\prototypes\actors\actor_player.lua

### classes
- class `sv_actor_player`
- class `cl_actor_player`

### functions
- `actor_player:register_properties(prop_registry)`
- `actor_player:on_init()`
- `sv_actor_player:register_properties(prop_registry)`
- `sv_actor_player:on_init(data_reader)`
- `sv_actor_player:on_load_state(dreader)`
- `sv_actor_player:init_inventory()`
- `sv_actor_player:on_update(dt)`
- `sv_actor_player:on_event(event_id, event)`
- `sv_actor_player:on_damage(damage, damage_type)`
- `sv_actor_player:on_death()`
- `sv_actor_player:on_shutdown()`
- `sv_actor_player:on_bhv_state_change(bhv_state, bhv_prev_state)`
- `sv_actor_player:action_move(id, input_params, output_params)`
- `sv_actor_player:action_attack(id, input_params, output_params)`
- `sv_actor_player:attack_primary(target_id)`
- `sv_actor_player:attack_secondary(target_id)`
- `sv_actor_player:make_step()`
- `sv_actor_player:select_weapon(_select_type, _cur_priority)`
- `cl_actor_player:on_hit(hit_pos, hit_dir, hit_amount, damage_type)`
- `cl_actor_player:on_player_death()`
- `cl_actor_player:register_properties(prop_registry)`
- `cl_actor_player:on_init()`
- `cl_actor_player:on_hold_item(item)`
- `cl_actor_player:on_update(dt)`

### properties (10)
- property `destroy_if_not_taken`
- property `health`
- property `loaded_ammo`
- property `player_name`
- property `run_backward_speed`
- property `run_forward_speed`
- property `run_strafe_speed`
- property `walk_backward_speed`
- property `walk_forward_speed`
- property `walk_strafe_speed`

### global assignments (5)
- global `actor_player`
- global `hide_hud_after_ms`
- global `last_action_timestamp`
- global `latest_timestamp`
- global `previous_autohide_state`

## engine\prototypes\ai\ai_anchor.lua

### classes
- class `sv_ai_anchor`
- class `cl_ai_anchor`

### functions
- `ai_anchor:register_properties(prop_registry)`
- `ai_anchor:on_init()`
- `sv_ai_anchor:register_properties(prop_registry)`
- `sv_ai_anchor:on_init(dreader)`
- `sv_ai_anchor:post_load_init()`
- `sv_ai_anchor:on_shutdown()`
- `sv_ai_anchor:on_update(dt)`
- `sv_ai_anchor:on_destroy()`
- `sv_ai_anchor:get_range()`
- `sv_ai_anchor:get_visual_config()`
- `sv_ai_anchor:activate()`
- `sv_ai_anchor:deactivate()`
- `sv_ai_anchor:set_occupy(occupier)`
- `sv_ai_anchor:is_occupied()`
- `sv_ai_anchor:am_i_occupier(occupier)`
- `sv_ai_anchor:get_occupier()`
- `sv_ai_anchor:set_wanted(wanter, dist_from_wanter)`
- `sv_ai_anchor:can_be_wanter(wanter, dist_from_wanter)`
- `sv_ai_anchor:is_auto_activate()`
- `sv_ai_anchor:set_active(is_true)`
- `sv_ai_anchor:set_enemy_in_fov(is_true)`
- `sv_ai_anchor:is_active()`
- `sv_ai_anchor:is_can_be_used()`
- `sv_ai_anchor:is_block_movement()`
- `sv_ai_anchor:is_use_inactive()`
- `sv_ai_anchor:is_block_turn()`
- `sv_ai_anchor:is_blind_attack_allowed()`
- `sv_ai_anchor:get_min_dist_to_enemy()`
- `sv_ai_anchor:get_max_dist_to_enemy()`
- `sv_ai_anchor:get_fov_to_enemy()`
- `sv_ai_anchor:get_priority()`
- `cl_ai_anchor:on_init()`

### properties (21)
- property `activate_on_event`
- property `active_time_max`
- property `active_time_min`
- property `allowed_attacks`
- property `auto_activate`
- property `blind_attack_allowed`
- property `block_movement`
- property `block_turn`
- property `debug_sphere_color`
- property `disallowed_attacks`
- property `fov_to_enemy`
- property `inactive_time_max`
- property `inactive_time_min`
- property `max_dist_to_enemy`
- property `min_dist_to_enemy`
- property `model_name`
- property `priority`
- property `random_activation`
- property `range`
- property `use_even_inactive`
- property `visual_config`

### global assignments (1)
- global `ai_anchor`

## engine\prototypes\ai\ai_controller_anchors.lua

### functions
- `sv_ai_controller_basic:on_detach_actor()`
- `sv_ai_controller_basic:drop_destroyed_anchors()`
- `sv_ai_controller_basic:add_tagpoint(tagpoint)`
- `sv_ai_controller_basic:use_anchor(anchor, use)`
- `sv_ai_controller_basic:use_attack_anchor(anchor, use)`
- `sv_ai_controller_basic:activate_anchor(anchor, need_to_activate)`
- `sv_ai_controller_basic:is_blind_attack_allowed()`
- `sv_ai_controller_basic:select_best_attack_anchor()`
- `sv_ai_controller_basic:evaluate_attack_anchors()`

## engine\prototypes\ai\ai_controller_attack.lua

### functions
- `sv_ai_controller_basic:read_attacks_params()`
- `sv_ai_controller_basic:general_attack_evaluator(info_index)`
- `sv_ai_controller_basic:attack_melee_evaluator(info_index)`
- `sv_ai_controller_basic:attack_jump_evaluator(info_index)`
- `sv_ai_controller_basic:attack_distant_evaluator(info_index)`
- `sv_ai_controller_basic:update_current_attack()`
- `sv_ai_controller_basic:process_attack(dt)`
- `sv_ai_controller_basic:halt_attack()`

## engine\prototypes\ai\ai_controller_basic.lua

### classes
- class `sv_ai_controller_basic`
- class `cl_ai_controller_basic`

### functions
- `ai_controller_basic:register_properties(prop_registry)`
- `ai_controller_basic:on_init()`
- `ai_controller_basic:register_properties(prop_registry)`
- `sv_ai_controller_basic:register_properties(prop_registry)`
- `sv_ai_controller_basic:on_init()`
- `sv_ai_controller_basic:post_load_init()`
- `sv_ai_controller_basic:on_attach_actor()`
- `sv_ai_controller_basic:on_load_state(dreader)`
- `sv_ai_controller_basic:on_save_state(dwriter)`
- `sv_ai_controller_basic:on_update(dt)`
- `sv_ai_controller_basic:update_alert_state()`
- `sv_ai_controller_basic:on_callback(callback_id, data_stream)`
- `cl_ai_controller_basic:register_properties(prop_registry)`
- `cl_ai_controller_basic:on_init()`

### global assignments (1)
- global `ai_controller_basic`

## engine\prototypes\ai\ai_controller_evaluators.lua

### functions
- `sv_ai_controller_basic:attack_evaluator()`
- `sv_ai_controller_basic:wander_evaluator()`
- `sv_ai_controller_basic:guard_evaluator()`
- `sv_ai_controller_basic:relocate_evaluator()`
- `sv_ai_controller_basic:flee_from_danger_evaluator()`

## engine\prototypes\ai\ai_controller_goals.lua

### classes
- class `goal_attack`
- class `goal_wander`
- class `goal_relocate`
- class `goal_guard`
- class `goal_flee_from_danger`

### functions
- `goal_abstract:clone()`
- `goal_attack:activate()`
- `goal_attack:process(dt)`
- `goal_attack:terminate()`
- `goal_attack:on_callback(callback_id, data_stream)`
- `goal_wander:activate()`
- `goal_wander:process(dt)`
- `goal_wander:terminate()`
- `goal_wander:on_callback(callback_id, data_stream)`
- `goal_relocate:activate()`
- `goal_relocate:process(dt)`
- `goal_relocate:terminate()`
- `goal_guard:activate()`
- `goal_guard:process(dt)`
- `goal_guard:terminate()`
- `goal_flee_from_danger:activate()`
- `goal_flee_from_danger:process(dt)`
- `goal_flee_from_danger:terminate()`
- `goal_flee_from_danger:on_callback(callback_id, data_stream)`

### global assignments (1)
- global `goal_abstract`

## engine\prototypes\areas\occlusion_area.lua

### classes
- class `sv_occlusion_area`
- class `cl_occlusion_area`

### functions
- `occlusion_area:register_properties(prop_registry)`
- `sv_occlusion_area:register_properties(prop_registry)`
- `sv_occlusion_area:on_init()`
- `sv_occlusion_area:on_shutdown()`
- `cl_occlusion_area:register_properties(prop_registry)`
- `cl_occlusion_area:on_init()`

### global assignments (1)
- global `occlusion_area`

## engine\prototypes\buttons\button.lua

### classes
- class `sv_button`
- class `cl_button`

### functions
- `button:register_properties(prop_registry)`
- `button:on_init()`
- `sv_button:register_properties(prop_registry)`
- `sv_button:on_init(dreader)`
- `sv_button:on_shutdown()`
- `sv_button:on_update(dt)`
- `sv_button:is_locked()`
- `sv_button:on_use()`
- `sv_button:switch_on()`
- `sv_button:switch_off()`
- `sv_button:switch_toggle()`
- `sv_button:in_switch_on()`
- `sv_button:in_switch_off()`
- `sv_button:in_switch_toggle()`
- `sv_button:InLock()`
- `sv_button:InUnlock()`
- `sv_button:OnLocked()`
- `sv_button:on_enter_switch_on()`
- `sv_button:on_update_switch_on()`
- `sv_button:on_enter_switch_off()`
- `sv_button:on_update_switch_off()`
- `cl_button:on_init()`

### properties (9)
- property `auto_disable`
- property `is_static`
- property `lock_snd`
- property `locked_snd`
- property `mass`
- property `switch_off_snd`
- property `switch_on_snd`
- property `switch_state`
- property `unlock_snd`

### global assignments (1)
- global `button`

## engine\prototypes\buttons\button_no_model.lua

### classes
- class `sv_button_no_model`
- class `cl_button_no_model`

### functions
- `button_no_model:register_properties(prop_registry)`
- `button_no_model:on_init()`
- `sv_button_no_model:register_properties(prop_registry)`
- `sv_button_no_model:on_init(dreader)`
- `sv_button_no_model:is_locked()`
- `sv_button_no_model:on_use()`
- `sv_button_no_model:switch_on()`
- `sv_button_no_model:switch_off()`
- `sv_button_no_model:switch_toggle()`
- `sv_button_no_model:in_switch_on()`
- `sv_button_no_model:in_switch_off()`
- `sv_button_no_model:in_switch_toggle()`
- `sv_button_no_model:OnLocked()`
- `sv_button_no_model:on_enter_switch_on()`
- `sv_button_no_model:on_update_switch_on()`
- `sv_button_no_model:on_enter_switch_off()`
- `sv_button_no_model:on_update_switch_off()`
- `cl_button_no_model:on_init()`

### properties (3)
- property `is_locked`
- property `is_usable`
- property `switch_state`

### global assignments (1)
- global `button_no_model`

## engine\prototypes\coroutines\coroutines_common.lua

### properties (1)
- property `next_level`

## engine\prototypes\coroutines\coroutines_prototypes.lua

### properties (5)
- property `ds2sn_file`
- property `filename0`
- property `head_mode`
- property `hud_hide`
- property `self_control`

## engine\prototypes\counter\counter.lua

### classes
- class `sv_counter`
- class `cl_counter`

### functions
- `counter:register_properties(prop_registry)`
- `sv_counter:register_properties(prop_registry)`
- `sv_counter:check(num)`
- `sv_counter:increase(sender, activator, input_data)`
- `sv_counter:decrease(sender, activator, input_data)`
- `cl_counter:register_properties(prop_registry)`

### properties (2)
- property `count_current`
- property `count_estimate`

### global assignments (1)
- global `counter`

## engine\prototypes\doors\door.lua

### classes
- class `sv_door`
- class `cl_door`

### functions
- `door:register_properties(prop_registry)`
- `door:on_init()`
- `sv_door:on_init()`
- `sv_door:on_use()`
- `sv_door:OnOpen()`
- `sv_door:OnClose()`
- `sv_door:OnBlocked()`
- `sv_door:OnToggle()`
- `sv_door:OnLocked()`
- `cl_door:on_init()`

### properties (6)
- property `close_snd`
- property `health_points`
- property `lock_snd`
- property `locked_snd`
- property `open_snd`
- property `unlock_snd`

### global assignments (1)
- global `door`

## engine\prototypes\doors\door_sound.lua

### classes
- class `sv_door_sound`
- class `cl_door_sound`

### functions
- `door_sound:register_properties(prop_registry)`
- `sv_door_sound:on_init()`
- `sv_door_sound:on_use()`
- `sv_door_sound:OnOpen()`
- `sv_door_sound:OnClose()`
- `sv_door_sound:OnBlocked()`
- `sv_door_sound:OnToggle()`
- `cl_door_sound:on_init()`

### properties (3)
- property `close_snd`
- property `health_points`
- property `open_snd`

### global assignments (1)
- global `door_sound`

## engine\prototypes\game_object.lua

### classes
- class `sv_game_object`
- class `cl_game_object`

### functions
- `game_object:register_properties(prop_registry)`
- `sv_game_object:on_init()`
- `sv_game_object:on_load_state(dreader)`
- `sv_game_object:on_save_state(dwriter)`
- `sv_game_object:on_shutdown()`
- `sv_game_object:on_update(dt)`
- `sv_game_object:init_properties_from_table(properties_table)`
- `sv_game_object:is_destroyed()`
- `sv_game_object:is_server_object()`
- `sv_game_object:is_client_object()`
- `cl_game_object:on_init()`
- `cl_game_object:on_shutdown()`
- `cl_game_object:on_update(dt)`
- `cl_game_object:is_server_object()`
- `cl_game_object:is_client_object()`
- `cl_game_object:is_destroyed()`

### global assignments (1)
- global `game_object`

## engine\prototypes\items\item_armor.lua

### classes
- class `sv_item_armor`
- class `cl_item_armor`

### functions
- `item_armor:register_properties(prop_registry)`
- `sv_item_armor:on_init()`
- `sv_item_armor:on_use(activator)`
- `sv_item_armor:on_take(activator)`
- `cl_item_armor:on_init()`
- `cl_item_armor:on_post_anims_init()`

### properties (3)
- property `armor_points`
- property `is_can_take`
- property `pp_on_take`

### global assignments (1)
- global `item_armor`

## engine\prototypes\items\item_medikit.lua

### classes
- class `sv_item_medikit`
- class `cl_item_medikit`

### functions
- `item_medikit:register_properties(prop_registry)`
- `sv_item_medikit:on_init()`
- `sv_item_medikit:on_use(activator)`
- `sv_item_medikit:on_take(activator)`
- `cl_item_medikit:on_post_anims_init()`

### properties (4)
- property `health_points`
- property `is_can_take`
- property `model_name`
- property `pp_on_take`

### global assignments (1)
- global `item_medikit`

## engine\prototypes\lifts\lift.lua

### classes
- class `sv_lift`
- class `cl_lift`

### functions
- `lift:register_properties(prop_registry)`
- `lift:on_init()`
- `sv_lift:on_init()`
- `sv_lift:OnLocked()`
- `sv_lift:OnMove()`
- `sv_lift:OnStop()`
- `sv_lift:OnPowerOn()`
- `sv_lift:OnPowerOff()`
- `sv_lift:OnMoved()`
- `sv_lift:OnStopped()`
- `sv_lift:OnBlocked()`
- `cl_lift:on_init()`

### properties (8)
- property `blocked_snd`
- property `locked_snd`
- property `move_snd`
- property `moved_snd`
- property `power_off_snd`
- property `power_on_snd`
- property `stop_snd`
- property `stopped_snd`

### global assignments (1)
- global `lift`

## engine\prototypes\objects\object_case.lua

### classes
- class `sv_object_case`
- class `cl_object_case`

### functions
- `object_case:register_properties(prop_registry)`
- `sv_object_case:register_properties(prop_registry)`
- `sv_object_case:on_init()`
- `sv_object_case:in_value(sender, activator, input_data)`
- `sv_object_case:in_random(sender, activator, input_data)`
- `cl_object_case:register_properties(prop_registry)`
- `cl_object_case:on_init()`

### properties (5)
- property `v0`
- property `v1`
- property `v2`
- property `v3`
- property `v4`

### global assignments (1)
- global `object_case`

## engine\prototypes\objects\object_circuit.lua

### classes
- class `sv_object_circuit`
- class `cl_object_circuit`

### functions
- `object_circuit:register_properties(prop_registry)`
- `object_circuit:on_init()`
- `sv_object_circuit:register_properties(prop_registry)`
- `sv_object_circuit:move_next_slot()`
- `sv_object_circuit:input(sender, activator, input_data)`
- `cl_object_circuit:register_properties(prop_registry)`

### properties (1)
- property `start_with`

### global assignments (1)
- global `object_circuit`

## engine\prototypes\objects\object_counter.lua

### classes
- class `sv_object_counter`
- class `cl_object_counter`

### functions
- `object_counter:register_properties(prop_registry)`
- `sv_object_counter:register_properties(prop_registry)`
- `sv_object_counter:on_init()`
- `sv_object_counter:check(num)`
- `sv_object_counter:add(sender, activator, input_data)`
- `sv_object_counter:sub(sender, activator, input_data)`
- `sv_object_counter:mul(sender, activator, input_data)`
- `sv_object_counter:set(sender, activator, input_data)`
- `sv_object_counter:set_ref(sender, activator, input_data)`
- `cl_object_counter:register_properties(prop_registry)`
- `cl_object_counter:on_init()`

### properties (2)
- property `ref_value`
- property `value`

### global assignments (1)
- global `object_counter`

## engine\prototypes\objects\object_flare.lua

### classes
- class `sv_object_flare`
- class `cl_object_flare`

### functions
- `object_flare:register_properties(prop_registry)`
- `sv_object_flare:register_properties(prop_registry)`
- `sv_object_flare:on_update(dt)`
- `cl_object_flare:register_properties(prop_registry)`
- `cl_object_flare:on_init()`
- `cl_object_flare:on_update(dt)`
- `cl_object_flare:on_tm_changed()`
- `cl_object_flare:on_shutdown()`
- `cl_object_flare:on_enable(is_enable)`

### properties (1)
- property `table_name`

### global assignments (1)
- global `object_flare`

## engine\prototypes\objects\object_quaker.lua

### classes
- class `sv_object_quaker`
- class `cl_object_quaker`

### functions
- `object_quaker:register_properties(prop_registry)`
- `sv_object_quaker:register_properties(prop_registry)`
- `sv_object_quaker:execute(sender, activator, input_data)`
- `cl_object_quaker:register_properties(prop_registry)`
- `cl_object_quaker:on_net_message(msg_id)`
- `cl_object_quaker:execute(sender, activator, input_data)`

### properties (3)
- property `effector_table`
- property `max_dist`
- property `min_dist`

### global assignments (1)
- global `object_quaker`

## engine\prototypes\objects\object_random.lua

### classes
- class `sv_object_random`
- class `cl_object_random`

### functions
- `object_random:register_properties(prop_registry)`
- `sv_object_random:register_properties(prop_registry)`
- `sv_object_random:OnUpdate(dt)`
- `cl_object_random:register_properties(prop_registry)`

### properties (2)
- property `random_time_max`
- property `random_time_min`

### global assignments (1)
- global `object_random`

## engine\prototypes\objects\object_spawner.lua

### classes
- class `sv_object_spawner`
- class `cl_object_spawner`

### functions
- `object_spawner:register_properties(prop_registry)`
- `sv_object_spawner:register_properties(prop_registry)`
- `sv_object_spawner:spawn(sender, activator, input_data)`
- `cl_object_spawner:register_properties(prop_registry)`

### properties (2)
- property `class_name`
- property `prop_table_name`

### global assignments (1)
- global `object_spawner`

## engine\prototypes\prototypes.lua

### global assignments (1)
- global `prototypes`

## engine\prototypes\script_helpers.lua

## engine\prototypes\timers\timer.lua

### classes
- class `sv_timer`
- class `cl_timer`

### functions
- `timer:register_properties(prop_registry)`
- `sv_timer:register_properties(prop_registry)`
- `sv_timer:on_update(dt)`
- `sv_timer:in_reset()`
- `sv_timer:in_tick()`
- `cl_timer:register_properties(prop_registry)`
- `cl_timer:on_init(dreader)`

### properties (7)
- property `local_time`
- property `next_time`
- property `ticks_count_max`
- property `ticks_count`
- property `time_left`
- property `time_max`
- property `time_min`

### global assignments (1)
- global `timer`

## engine\prototypes\triggers\area_set_prop.lua

### classes
- class `sv_area_set_prop`
- class `cl_area_set_prop`

### functions
- `area_set_prop:register_properties(prop_registry)`
- `sv_area_set_prop:on_init()`
- `sv_area_set_prop:register_properties(prop_registry)`
- `sv_area_set_prop:set_prop(sender, activator, input_data)`
- `sv_area_set_prop:OnEnter(activator)`
- `sv_area_set_prop:OnPhysicsAfterStep(activator)`
- `cl_area_set_prop:register_properties(prop_registry)`

### global assignments (1)
- global `area_set_prop`

## engine\prototypes\triggers\trigger_ai_ctrl.lua

### classes
- class `sv_trigger_ai_ctrl`
- class `cl_trigger_ai_ctrl`

### functions
- `sv_trigger_ai_ctrl:register_properties(prop_registry)`
- `sv_trigger_ai_ctrl:out_execute(activator)`
- `sv_trigger_ai_ctrl:execute(sender, activator, input_data)`
- `sv_trigger_ai_ctrl:call_ai_here(sender, activator, input_data)`

### global assignments (1)
- global `trigger_ai_ctrl`

## engine\prototypes\triggers\trigger_check_inventory.lua

### classes
- class `sv_trigger_check_inventory`
- class `cl_trigger_check_inventory`

### functions
- `trigger_check_inventory:register_properties(prop_registry)`
- `sv_trigger_check_inventory:register_properties(prop_registry)`
- `sv_trigger_check_inventory:on_init()`
- `sv_trigger_check_inventory:is_need_react(activator)`
- `cl_trigger_check_inventory:register_properties(prop_registry)`

### properties (1)
- property `item_name`

### global assignments (1)
- global `trigger_check_inventory`

## engine\prototypes\triggers\trigger_damage.lua

### classes
- class `sv_trigger_damage`
- class `cl_trigger_damage`

### functions
- `trigger_damage:register_properties(prop_registry)`
- `sv_trigger_damage:register_properties(prop_registry)`
- `sv_trigger_damage:on_init()`
- `sv_trigger_damage:damage(activator)`
- `sv_trigger_damage:OnEnter(activator)`
- `sv_trigger_damage:OnIn(activator)`
- `sv_trigger_damage:OnExit(activator)`
- `cl_trigger_damage:register_properties(prop_registry)`

### properties (4)
- property `damage_amount`
- property `damage_delay`
- property `damage_frequency`
- property `damage_type`

### global assignments (1)
- global `trigger_damage`

## engine\prototypes\triggers\trigger_hitable.lua

### classes
- class `sv_trigger_hitable`
- class `cl_trigger_damage`

### functions
- `trigger_hitable:register_properties(prop_registry)`
- `sv_trigger_hitable:register_properties(prop_registry)`
- `sv_trigger_hitable:on_init()`
- `sv_trigger_damage:OnEnter(activator)`
- `sv_trigger_damage:OnIn(activator)`
- `sv_trigger_damage:OnExit(activator)`
- `cl_trigger_damage:register_properties(prop_registry)`

### properties (4)
- property `damage_amount`
- property `damage_delay`
- property `damage_frequency`
- property `damage_type`

### global assignments (1)
- global `trigger_hitable`

## engine\prototypes\triggers\trigger_kill.lua

### classes
- class `sv_trigger_kill`
- class `cl_trigger_kill`

### functions
- `trigger_kill:register_properties(prop_registry)`
- `sv_trigger_kill:register_properties(prop_registry)`
- `sv_trigger_kill:OnInit()`
- `sv_trigger_kill:OnEnter(activator)`
- `cl_trigger_kill:register_properties(prop_registry)`

### global assignments (1)
- global `trigger_kill`

## engine\prototypes\triggers\trigger_level.lua

### classes
- class `sv_trigger_level`
- class `cl_trigger_level`

### functions
- `trigger_level:register_properties(prop_registry)`
- `sv_trigger_level:register_properties(prop_registry)`
- `sv_trigger_level:on_init()`
- `sv_trigger_level:OnEnter(activator)`
- `cl_trigger_level:register_properties(prop_registry)`

### properties (1)
- property `next_level`

### global assignments (1)
- global `trigger_level`

## engine\prototypes\triggers\trigger_quit.lua

### classes
- class `sv_trigger_quit`
- class `cl_trigger_quit`

### functions
- `trigger_quit:register_properties(prop_registry)`
- `sv_trigger_quit:register_properties(prop_registry)`
- `sv_trigger_quit:on_init()`
- `sv_trigger_quit:OnEnter(activator)`
- `cl_trigger_quit:register_properties(prop_registry)`

### global assignments (1)
- global `trigger_quit`

## engine\prototypes\triggers\trigger_teleport.lua

### classes
- class `sv_trigger_teleport`
- class `cl_trigger_teleport`

### functions
- `trigger_teleport:register_properties(prop_registry)`
- `sv_trigger_teleport:register_properties(prop_registry)`
- `sv_trigger_teleport:on_init()`
- `cl_trigger_teleport:register_properties(prop_registry)`

### global assignments (1)
- global `trigger_teleport`

## engine\prototypes\triggers\trigger_teleport_target.lua

### classes
- class `sv_trigger_teleport_target`
- class `cl_trigger_teleport_target`

### functions
- `sv_trigger_teleport_target:register_properties(prop_registry)`
- `sv_trigger_teleport_target:teleport(sender, activator, input_data)`

### global assignments (1)
- global `trigger_teleport_target`

## engine\prototypes\triggers\trigger_visible.lua

### classes
- class `sv_trigger_visible`
- class `cl_trigger_visible`

### functions
- `trigger_visible:register_properties(prop_registry)`
- `sv_trigger_visible:register_properties(prop_registry)`
- `sv_trigger_visible:on_init()`
- `sv_trigger_visible:on_update(dt)`
- `sv_trigger_visible:in_visibility()`
- `sv_trigger_visible:out_visibility()`
- `cl_trigger_visible:register_properties(prop_registry)`

### properties (5)
- property `enter_delay`
- property `fov`
- property `is_need_trace`
- property `leave_delay`
- property `max_distance`

### global assignments (1)
- global `trigger_visible`

## engine\prototypes\weapons\ammo_basic.lua

### classes
- class `sv_ammo_basic`
- class `cl_ammo_basic`

### functions
- `ammo_basic:register_properties(prop_registry)`
- `ammo_basic:on_init()`
- `sv_ammo_basic:register_properties(prop_registry)`
- `sv_ammo_basic:on_init()`
- `sv_ammo_basic:on_use(activator)`
- `sv_ammo_basic:on_take(_holder)`
- `cl_ammo_basic:register_properties(prop_registry)`
- `cl_ammo_basic:on_init()`

### properties (2)
- property `ammo_stored`
- property `is_can_take`

### global assignments (1)
- global `ammo_basic`

## engine\prototypes\weapons\ammo_boxes.lua

### classes
- class `_server_table`
- class `_client_table`

### properties (7)
- property `ammo_capacity`
- property `ammo_name`
- property `ammo_stored`
- property `is_can_take`
- property `model_name`
- property `pp_on_take`
- property `sound_on_take`

## engine\prototypes\weapons\ammo_missiles.lua

### classes
- class `_server_table`
- class `_client_table`

### properties (1)
- property `model_name`

## engine\prototypes\weapons\weapon_automatic.lua

### classes
- class `sv_weapon_automatic`
- class `cl_weapon_automatic`

### functions
- `weapon_automatic:on_init()`
- `sv_weapon_automatic:register_properties(prop_registry)`
- `sv_weapon_automatic:on_init()`
- `sv_weapon_automatic:event_lever1_down()`
- `sv_weapon_automatic:event_lever2_down()`
- `sv_weapon_automatic:event_lever1_up()`
- `sv_weapon_automatic:on_enter_fire_finish()`
- `sv_weapon_automatic:on_update_fire_finish()`
- `cl_weapon_automatic:on_init()`

### global assignments (1)
- global `weapon_automatic`

## engine\prototypes\weapons\weapon_basic.lua

### classes
- class `sv_weapon_basic`
- class `cl_weapon_basic`

### functions
- `weapon_basic:prepare_visual_state_info()`
- `weapon_basic:add_animations(_player_name)`
- `weapon_basic:get_cur_player_name()`
- `weapon_basic:is_player_playing(_player_name, _level_name)`
- `weapon_basic:register_properties(prop_registry)`
- `weapon_basic:on_init()`
- `sv_weapon_basic:visualize_state(fsm, states_visual_info_table, state_name, visual_idx)`
- `sv_weapon_basic:register_properties(prop_registry)`
- `sv_weapon_basic:on_init()`
- `sv_weapon_basic:on_event(event_id, event)`
- `sv_weapon_basic:event_lever1_down()`
- `sv_weapon_basic:event_lever1_up()`
- `sv_weapon_basic:event_lever2_down()`
- `sv_weapon_basic:event_lever2_up()`
- `sv_weapon_basic:is_hidden()`
- `sv_weapon_basic:on_selected()`
- `sv_weapon_basic:on_deselected()`
- `sv_weapon_basic:on_take(_actor)`
- `sv_weapon_basic:on_drop()`
- `sv_weapon_basic:on_enter_show()`
- `sv_weapon_basic:on_update_show()`
- `sv_weapon_basic:on_enter_idle()`
- `sv_weapon_basic:on_update_idle()`
- `sv_weapon_basic:on_enter_hide()`
- `sv_weapon_basic:on_update_hide()`
- `sv_weapon_basic:on_enter_hidden()`
- `sv_weapon_basic:on_enter_fire()`
- `sv_weapon_basic:on_update_fire()`
- `sv_weapon_basic:on_shutdown()`
- `sv_weapon_basic:on_update(dt)`
- `cl_weapon_basic:register_properties(prop_registry)`
- `cl_weapon_basic:on_init()`
- `cl_weapon_basic:on_take()`
- `cl_weapon_basic:on_enter_fire()`
- `cl_weapon_basic:on_enter_show()`
- `cl_weapon_basic:on_enter_hide()`
- `cl_weapon_basic:on_loaded_ammo_changed()`
- `cl_weapon_basic:on_all_ammo_changed()`

### properties (6)
- property `all_ammo`
- property `cur_player_name`
- property `enable_ammo`
- property `loaded_ammo`
- property `marked_to_delete`
- property `priority`

### global assignments (4)
- global `snd_weapon_common`
- global `snd_weapon_reload`
- global `snd_weapon_shot`
- global `weapon_basic`

## engine\prototypes\weapons\weapon_firearm.lua

### classes
- class `sv_weapon_firearm`
- class `cl_weapon_firearm`

### functions
- `weapon_firearm:on_init()`
- `weapon_firearm:register_properties(prop_registry)`
- `sv_weapon_firearm:register_properties(prop_registry)`
- `sv_weapon_firearm:on_init()`
- `sv_weapon_firearm:set_zoom(zoom_on)`
- `sv_weapon_firearm:on_event(event_id, event)`
- `sv_weapon_firearm:event_lever1_down()`
- `sv_weapon_firearm:event_lever2_down()`
- `sv_weapon_firearm:event_reload()`
- `sv_weapon_firearm:on_use(_actor)`
- `sv_weapon_firearm:on_selected()`
- `sv_weapon_firearm:on_deselected()`
- `sv_weapon_firearm:on_enter_hide()`
- `sv_weapon_firearm:calc_ammo_count()`
- `sv_weapon_firearm:can_fire()`
- `sv_weapon_firearm:is_empty()`
- `sv_weapon_firearm:can_reload()`
- `sv_weapon_firearm:reload_ammo()`
- `sv_weapon_firearm:visualize_shoot_effects()`
- `sv_weapon_firearm:deactivate_shoot_effects()`
- `sv_weapon_firearm:on_enter_idle()`
- `sv_weapon_firearm:on_enter_fire()`
- `sv_weapon_firearm:on_update_fire()`
- `sv_weapon_firearm:on_enter_fire_finish()`
- `sv_weapon_firearm:on_update_fire_finish()`
- `sv_weapon_firearm:on_enter_zoom_in()`
- `sv_weapon_firearm:on_update_zoom_in()`
- `sv_weapon_firearm:on_enter_zoom_out()`
- `sv_weapon_firearm:on_update_zoom_out()`
- `sv_weapon_firearm:on_enter_reload()`
- `sv_weapon_firearm:on_update_reload()`
- `sv_weapon_firearm:on_shutdown()`
- `cl_weapon_firearm:register_properties(prop_registry)`
- `cl_weapon_firearm:on_init()`
- `cl_weapon_firearm:on_enter_zoom_in()`
- `cl_weapon_firearm:on_enter_zoom_out()`
- `cl_weapon_firearm:on_enter_show()`
- `cl_weapon_firearm:on_enter_hide()`

### properties (7)
- property `all_ammo`
- property `ammo_capacity`
- property `ammo_stored`
- property `destroy_if_not_taken`
- property `is_can_take`
- property `marked_to_delete`
- property `max_ammo`

### global assignments (1)
- global `weapon_firearm`

## engine\prototypes\weapons\weapon_givers.lua

### classes
- class `_server_table`
- class `_client_table`

## engine\prototypes\weapons\weapon_missile.lua

### classes
- class `sv_weapon_missile`
- class `cl_weapon_missile`

### functions
- `weapon_missile:on_init()`
- `weapon_missile:register_properties(prop_registry)`
- `sv_weapon_missile:register_properties(prop_registry)`
- `sv_weapon_missile:on_init()`
- `sv_weapon_missile:can_be_selected()`
- `sv_weapon_missile:event_reload()`
- `sv_weapon_missile:event_lever1_down()`
- `sv_weapon_missile:event_lever1_up()`
- `sv_weapon_missile:on_enter_fire_start()`
- `sv_weapon_missile:on_update_fire_start()`
- `sv_weapon_missile:on_enter_fire()`
- `sv_weapon_missile:on_event(event_id, event)`
- `sv_weapon_missile:on_update_fire()`
- `sv_weapon_missile:on_enter_fire_finish()`
- `sv_weapon_missile:on_update_fire_finish()`
- `sv_weapon_missile:on_enter_hide()`
- `sv_weapon_missile:event_lever2_down()`
- `cl_weapon_missile:on_init()`
- `cl_weapon_missile:register_properties(prop_registry)`

### properties (2)
- property `max_velocity`
- property `min_velocity`

### global assignments (1)
- global `weapon_missile`

## engine\render\common\r_conv_tables.lua

### global assignments (1)
- global `vis_materials_conversion_table`

## engine\render\materials\r_materials.lua

### global assignments (1)
- global `vis_materials`

## engine\render\surfaces\r_surfaces.lua

### global assignments (1)
- global `vis_surfaces`

## engine\scripts.lua

## engine\sound_system.lua

### global assignments (1)
- global `sound_system`

## engine\utils.lua

### functions
- `utils:traceback()`
- `utils:inherit(...)`
- `utils:merge_arrays(...)`
- `utils:insert_array(dest, source)`
- `utils:clone(table_to_clone)`
- `utils:assign(obj)`
- `utils:merge(dest,source,recursive)`
- `utils:merge_with_functions(dest,source,recursive)`
- `utils:count(_table)`
- `utils:vec3_dist_sqrt(v1, v2)`
- `utils:create_table_from_string(str)`
- `utils:get_aspect_ratio()`
- `utils:get_corrected_fov(fov)`

### global assignments (3)
- global `o`
- global `original_assert`
- global `utils`

## you_are_empty\coroutines\coroutines.lua

## you_are_empty\coroutines\coroutines_video.lua

## you_are_empty\coroutines\levels\coroutines_aitest1.lua

## you_are_empty\coroutines\levels\coroutines_futur.lua

## you_are_empty\coroutines\levels\coroutines_gor.lua

## you_are_empty\coroutines\levels\coroutines_gor_part_2.lua

## you_are_empty\coroutines\levels\coroutines_gorkonec.lua

## you_are_empty\coroutines\levels\coroutines_grsvt.lua

## you_are_empty\coroutines\levels\coroutines_kinostreet.lua

## you_are_empty\coroutines\levels\coroutines_kinostreet2.lua

## you_are_empty\coroutines\levels\coroutines_kolhoz.lua

## you_are_empty\coroutines\levels\coroutines_kolhoz_part2.lua

## you_are_empty\coroutines\levels\coroutines_krovli.lua

## you_are_empty\coroutines\levels\coroutines_lastlevel.lua

## you_are_empty\coroutines\levels\coroutines_lastzlo.lua

## you_are_empty\coroutines\levels\coroutines_meat.lua

## you_are_empty\coroutines\levels\coroutines_meat_part2.lua

## you_are_empty\coroutines\levels\coroutines_med1.lua

## you_are_empty\coroutines\levels\coroutines_med2.lua

## you_are_empty\coroutines\levels\coroutines_met6.lua

## you_are_empty\coroutines\levels\coroutines_metro.lua

## you_are_empty\coroutines\levels\coroutines_parall.lua

## you_are_empty\coroutines\levels\coroutines_parall_part2.lua

## you_are_empty\coroutines\levels\coroutines_parall_part3.lua

## you_are_empty\coroutines\levels\coroutines_poh.lua

## you_are_empty\coroutines\levels\coroutines_theatre.lua

## you_are_empty\coroutines\levels\coroutines_wall.lua

## you_are_empty\effectors\effectors.lua

### global assignments (2)
- global `bob_factor`
- global `effectors`

## you_are_empty\effects\actors\man_expl_fog.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\actors\man_kolhoz_fog.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\actors\pfx_electro_attack.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\actors\pfx_electro_attack_start.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\actors\pfx_electro_fireball.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\actors\pfx_electro_fireball_close.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\actors\pfx_electro_fireball_expl.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\actors\pfx_electro_smog.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\actors\pfx_gomnoed_spit.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\actors\pfx_gomnoed_spit_expl.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\actors\pfx_pig_expl.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\climb\climb_metal_ladder.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_beton.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_body_beton_hard.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\coll_body_beton_light.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\coll_body_beton_med.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\coll_glass.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_metal.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_metal_barrel.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_metal_bucket.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_metal_thin.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_softbody_light.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\coll_stone.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_wood.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_wood_box_big.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\coll_wood_box_small.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_canister.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_chaynik.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_firestuff.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_katalka.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_keramics.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_kolyaska.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_kreslo.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_metal_bidon.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_metal_luk.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_metal_serp.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_palma.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_phone.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_rat_body.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_taburet.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_urna.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_vehicle.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\custom_materials\coll_wood_barrel.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_body_beton_hard.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_body_beton_light.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_body_beton_med.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_body_beton_tangent.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_carpet.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_default.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_ground.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_metal.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_metal_thin.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_stone.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\collide\pairs\coll_grenade_wood.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall_death.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall1.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall2.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall3.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall4.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fall\fall5.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\fx_light_yellow1.lua

### global assignments (1)
- global `light_desc`

## you_are_empty\effects\hit\hit_beton.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_beton_machinegun.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_beton_mauzer.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_beton_shotgun.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_body_bullet.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_body_melee_metal.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_body_melee_wood.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\Hit_BodyBlood.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_box_beton.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_chaynik.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_fence.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_fence_no_decals.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_flares.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\hit\hit_glass1.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_ground.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_ground_spanner.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_katalka.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_kreslo.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_mauzer.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_barrel.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_bidon.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_bucket.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_spaner.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_spanner.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_spanner_thin.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_metal_thin.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_obrez.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_palma.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_paper.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_papper.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_phone.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_piano.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_rubber.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_sand.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_chaynik.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_glass.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_katalka.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_metal.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_metal_barrel.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_metal_bucket.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_sand.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_stone.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_tile.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_vehicle.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_water.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_wood_box_big.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_wood_box_small.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_spanner_zerno.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_sparks01.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_stone.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_stone_mauzer.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_stucco.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_taburet.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_tile.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_vehicle.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_water.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_wood_box_big.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_wood_box_small.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_wood01.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\hit_zerno.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit\mauzer_konveer.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit_beton.lua

### global assignments (3)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`

## you_are_empty\effects\hit_bodyblood.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit_box_beton.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit_mauzer.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit_obrez.lua

### global assignments (3)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`

## you_are_empty\effects\hit_spanner.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\hit_sparks01.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\hit_wood01.lua

### global assignments (3)
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\jumps\jump_main.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_beton.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_derevo.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_graviy.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_luja.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_metal.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_stone.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lands\land_trava.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\lights\pfx_cone2_dust.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\lights\pfx_cone2_m08_rays.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\lights\pfx_glow1.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\lights\pfx_neon1_dust.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\man_zvuk_effect.lua

### global assignments (2)
- global `light_desc`
- global `sound_desc`

## you_are_empty\effects\mandim.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\mandimslow.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\map_specific\mandim_theatre.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\map_specific\pfx_gorkonec_fog1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_grsvt_gasroom.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_grsvt_gasroom1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_grsvt_gasroom2.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_domna.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_flame01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_fog_pump.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_grill.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_lava1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_lava2.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_rotor.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_shaft1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_shaft2.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_meat_tubesbg.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_metro_vent1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_wall_burning01.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\map_specific\pfx_wall_dust01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_wall_dust02.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\map_specific\pfx_wall_expl01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_wall_expl02.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\map_specific\pfx_wall_tube_anim1.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\map_specific\pfx_wall_zil_exhaust.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\objects\pfx_clock_hang_destroy.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\objects\pfx_exhaust_idle.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\objects\pfx_gazirovka_destroy.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\objects\pfx_gazirovka_glow.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\objects\pfx_glass_plafon.lua

### global assignments (2)
- global `auto_delete`
- global `sound_desc`

## you_are_empty\effects\pfx_burning_bottle.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_burning_car.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_burning_small.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_burning01.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_burning02.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_dust02.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_dust03_spotlight.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_expl_bottle.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_expl_car.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_expl01.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_expl01_big.lua

### global assignments (3)
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_flame_anim.lua

### global assignments (2)
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\pfx_flame01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_flame02.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_flame03.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_fog01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_fog02.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_glass1.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_meat_flame01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_rain.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_big.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_mid.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_mid_+x.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_sm.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_sm_blue.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_sm_green.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01_sm_red.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01a.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_smoke01b.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_blue01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_blue01a.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_blue02.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_blue02a.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_electro01.lua

### global assignments (4)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_sparks_electro02.lua

### global assignments (3)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_test1.lua

### global assignments (4)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\pfx_sparks_yellow01.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_yellow01a.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_yellow02.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\pfx_sparks_yellow02a.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\pfx_steam01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_steam01_big.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_steam01_mid.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_test_strip1.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\pfx_wall_dust01.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\rat_blood.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\shoot_obrez.lua

### global assignments (3)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`

## you_are_empty\effects\soundfx\pfx_derej.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_derejgolos.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_pallet_wood01_debris.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_radio.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_scene_gor_truck.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_scene_gor_truck_crash.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\soundfx\pfx_scene_gor_truck_start.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\jump_main.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_beton.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_carpet.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_derevo.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_graviy.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_luja.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_metal.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_metal_ladder.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_metal_thin.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_sand.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_stone.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_trava.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\steps\steps_water.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\stul_crash.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\telo_beton.lua

### global assignments (1)
- global `sound_desc`

## you_are_empty\effects\telo_beton_hard.lua

### global assignments (4)
- global `auto_delete`
- global `decal_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\test_effect.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\test_psys.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\wall_blood.lua

### global assignments (2)
- global `decal_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_expl_grenade.lua

### global assignments (4)
- global `decal_desc`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_flamethrower1.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_flamethrower1_nozzle.lua

### global assignments (2)
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_hit_shpric.lua

### global assignments (3)
- global `auto_delete`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_shells_machinegun.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shells_shotgun.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_ded.lua

### global assignments (4)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_shot_machinegun.lua

### global assignments (4)
- global `auto_delete`
- global `custom_render`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_mauzer.lua

### global assignments (3)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_nailgun.lua

### global assignments (3)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_organ.lua

### global assignments (3)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_rifle.lua

### global assignments (4)
- global `auto_delete`
- global `custom_render`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_shotgun.lua

### global assignments (4)
- global `auto_delete`
- global `custom_render`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_soldier.lua

### global assignments (4)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`
- global `sound_desc`

## you_are_empty\effects\weapons\pfx_shot_trace.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_shot_trace_fp.lua

### global assignments (2)
- global `auto_delete`
- global `partice_system_desc`

## you_are_empty\effects\weapons\pfx_welder_nozzle.lua

### global assignments (3)
- global `auto_delete`
- global `light_desc`
- global `partice_system_desc`

## you_are_empty\flares\flares.lua

## you_are_empty\flares\flares_custom.lua

### global assignments (1)
- global `meat_m06_tunnel_end`

## you_are_empty\flares\flares_default.lua

### global assignments (9)
- global `cone1`
- global `cone2`
- global `point01_anamorphic`
- global `point01_lens_anamorphic`
- global `point1_blue`
- global `point1_neon`
- global `point1_red`
- global `point1_yellow_glow`
- global `point1_yellow`

## you_are_empty\flares\test_flare.lua

### global assignments (3)
- global `flare_test01`
- global `flare_test02`
- global `my_flare`

## you_are_empty\game_globals.lua

### global assignments (6)
- global `g_damage_type_affect_armor`
- global `g_damage_type`
- global `g_environment_effects`
- global `g_first_level`
- global `g_intermediate_videos`
- global `g_weapon_slots`

## you_are_empty\hud\hud.lua

### global assignments (5)
- global `aspect_ratio_correction`
- global `aspect_ratio`
- global `health_digits_size`
- global `hud`
- global `window_width`

## you_are_empty\materials\materials.lua

### global assignments (2)
- global `materials_interactions_infos`
- global `materials`

## you_are_empty\materials\materials_interactions_carrier.lua

## you_are_empty\materials\materials_interactions_collisions.lua

## you_are_empty\materials\materials_interactions_default.lua

## you_are_empty\materials\materials_interactions_steps.lua

## you_are_empty\materials\materials_interactions_weapons.lua

## you_are_empty\materials\materials_pairs.lua

### global assignments (1)
- global `materials_pairs`

## you_are_empty\materials\materials_weapons.lua

## you_are_empty\params_view\headers_desc.lua

### global assignments (4)
- global `actor_attack_headers`
- global `actor_headers`
- global `ammo_missile_headers`
- global `weapon_headers`

## you_are_empty\params_view\params_view.lua

### global assignments (1)
- global `HTMLStyles`

## you_are_empty\particles\prt_shootground.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\particles\prt_smoke.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\particles\prt_work.lua

### global assignments (1)
- global `partice_system_desc`

## you_are_empty\postprocesses\damage\bang.lua

## you_are_empty\postprocesses\damage\blasts.lua

## you_are_empty\postprocesses\damage\burns.lua

## you_are_empty\postprocesses\damage\electro.lua

## you_are_empty\postprocesses\damage\falls.lua

## you_are_empty\postprocesses\damage\gunshots.lua

## you_are_empty\postprocesses\damage\knocks.lua

## you_are_empty\postprocesses\damage\shpr.lua

## you_are_empty\postprocesses\damage\shpr_back.lua

## you_are_empty\postprocesses\damage\test.lua

## you_are_empty\postprocesses\damage\test_edetection.lua

## you_are_empty\postprocesses\damage\test_knock_back.lua

## you_are_empty\postprocesses\damage\test2.lua

## you_are_empty\postprocesses\postprocesses.lua

### global assignments (1)
- global `postprocesses`

## you_are_empty\preprocessor_tests\preprocessor_test.lua

### global assignments (5)
- global `comment`
- global `pptest_sum`
- global `tmp`
- global `var1`
- global `var2`

## you_are_empty\preprocessor_tests\preprocessor_test_include.lua

## you_are_empty\preprocessor_tests\preprocessor_test_include2.lua

## you_are_empty\prototypes\actors\actor_balerun.lua

### classes
- class `sv_actor_balerun`
- class `cl_actor_balerun`

### functions
- `actor_balerun:on_init()`
- `sv_actor_balerun:register_properties(prop_registry)`
- `sv_actor_balerun:on_init()`
- `cl_actor_balerun:on_init()`

## you_are_empty\prototypes\actors\actor_budyonovets.lua

### classes
- class `sv_actor_budyonovets`
- class `cl_actor_budyonovets`

### functions
- `actor_budyonovets:on_init()`
- `sv_actor_budyonovets:register_properties(prop_registry)`
- `sv_actor_budyonovets:on_init()`
- `cl_actor_budyonovets:on_init()`

## you_are_empty\prototypes\actors\actor_bumper.lua

### classes
- class `sv_actor_bumper`
- class `cl_actor_bumper`

### functions
- `actor_bumper:on_init()`
- `sv_actor_bumper:register_properties(prop_registry)`
- `sv_actor_bumper:on_init()`
- `cl_actor_bumper:on_init()`

## you_are_empty\prototypes\actors\actor_butcher.lua

### classes
- class `sv_actor_butcher`
- class `cl_actor_butcher`

### functions
- `actor_butcher:on_init()`
- `sv_actor_butcher:register_properties(prop_registry)`
- `sv_actor_butcher:on_init()`
- `cl_actor_butcher:on_init()`

## you_are_empty\prototypes\actors\actor_ded.lua

### classes
- class `sv_actor_ded`
- class `cl_actor_ded`

### functions
- `actor_ded:on_init()`
- `actor_ded:register_properties(prop_registry)`
- `sv_actor_ded:register_properties(prop_registry)`
- `sv_actor_ded:on_init()`
- `sv_actor_ded:on_enter_reload()`
- `cl_actor_ded:on_init()`
- `cl_actor_ded:register_properties(prop_registry)`

### properties (1)
- property `reload_on_knee`

## you_are_empty\prototypes\actors\actor_dog.lua

### classes
- class `sv_actor_dog`
- class `cl_actor_dog`

### functions
- `actor_dog:on_init()`
- `sv_actor_dog:register_properties(prop_registry)`
- `sv_actor_dog:on_init()`
- `cl_actor_dog:on_init()`

## you_are_empty\prototypes\actors\actor_electro.lua

### classes
- class `sv_actor_electro`
- class `cl_actor_electro`

### functions
- `actor_electro:on_init()`
- `sv_actor_electro:register_properties(prop_registry)`
- `sv_actor_electro:on_init()`
- `sv_actor_electro:on_enter_attack()`
- `sv_actor_electro:on_update_attack()`
- `sv_actor_electro:on_exit_attack()`
- `cl_actor_electro:on_init()`

## you_are_empty\prototypes\actors\actor_fireman.lua

### classes
- class `sv_actor_fireman`
- class `cl_actor_fireman`

### functions
- `actor_fireman:on_init()`
- `sv_actor_fireman:register_properties(prop_registry)`
- `sv_actor_fireman:on_init()`
- `sv_actor_fireman:on_enter_attack_jump_land()`
- `cl_actor_fireman:on_init()`

## you_are_empty\prototypes\actors\actor_flamethrower.lua

### classes
- class `sv_actor_flamethrower`
- class `cl_actor_flamethrower`

### functions
- `actor_flamethrower:on_init()`
- `sv_actor_flamethrower:register_properties(prop_registry)`
- `sv_actor_flamethrower:on_init()`
- `sv_actor_flamethrower:on_enter_attack_shot_burst()`
- `sv_actor_flamethrower:on_exit_attack_shot_burst()`
- `sv_actor_flamethrower:on_inslot_disable(sender, activator, input_data)`
- `sv_actor_flamethrower:on_inslot_enable(sender, activator, input_data)`
- `sv_actor_flamethrower:on_shutdown()`
- `cl_actor_flamethrower:on_init()`

## you_are_empty\prototypes\actors\actor_gomnoed.lua

### classes
- class `sv_actor_gomnoed`
- class `cl_actor_gomnoed`

### functions
- `actor_gomnoed:on_init()`
- `sv_actor_gomnoed:register_properties(prop_registry)`
- `sv_actor_gomnoed:on_init()`
- `cl_actor_gomnoed:on_init()`

## you_are_empty\prototypes\actors\actor_hen.lua

### classes
- class `sv_actor_hen`
- class `cl_actor_hen`

### functions
- `actor_hen:on_init()`
- `sv_actor_hen:register_properties(prop_registry)`
- `sv_actor_hen:on_init()`
- `cl_actor_hen:on_init()`

## you_are_empty\prototypes\actors\actor_karl.lua

### classes
- class `sv_actor_karl`
- class `cl_actor_karl`

### functions
- `actor_karl:on_init()`
- `sv_actor_karl:register_properties(prop_registry)`
- `sv_actor_karl:on_init()`
- `sv_actor_karl:on_inslot_disable(sender, activator, input_data)`
- `sv_actor_karl:on_inslot_enable(sender, activator, input_data)`
- `sv_actor_karl:on_shutdown()`
- `cl_actor_karl:on_init()`

## you_are_empty\prototypes\actors\actor_kolhoz.lua

### classes
- class `sv_actor_kolhoz`
- class `cl_actor_kolhoz`

### functions
- `actor_kolhoz:on_init()`
- `sv_actor_kolhoz:register_properties(prop_registry)`
- `sv_actor_kolhoz:on_init()`
- `cl_actor_kolhoz:on_init()`

## you_are_empty\prototypes\actors\actor_kulibin.lua

### classes
- class `sv_actor_kulibin`
- class `cl_actor_kulibin`

### functions
- `actor_kulibin:on_init()`
- `sv_actor_kulibin:register_properties(prop_registry)`
- `sv_actor_kulibin:on_init(dreader)`
- `sv_actor_kulibin:on_load_state(dreader)`
- `sv_actor_kulibin:post_load_init()`
- `sv_actor_kulibin:dont_shoot(sender, activator, input_data)`
- `sv_actor_kulibin:dont_shoot_end()`
- `sv_actor_kulibin:begin_talk(sender, activator, input_data)`
- `sv_actor_kulibin:talk_start()`
- `sv_actor_kulibin:talk_finishing()`
- `sv_actor_kulibin:talk_is_over()`
- `cl_actor_kulibin:on_init()`

### properties (1)
- property `enemies_objects`

## you_are_empty\prototypes\actors\actor_madman.lua

### classes
- class `sv_actor_madman`
- class `cl_actor_madman`

### functions
- `actor_madman:on_init()`
- `sv_actor_madman:register_properties(prop_registry)`
- `sv_actor_madman:on_init()`
- `cl_actor_madman:on_init()`

## you_are_empty\prototypes\actors\actor_moto.lua

### classes
- class `sv_actor_moto`
- class `cl_actor_moto`

### functions
- `actor_moto:on_init()`
- `sv_actor_moto:register_properties(prop_registry)`
- `sv_actor_moto:on_init()`
- `sv_actor_moto:on_enter_attack_shot_run()`
- `cl_actor_moto:on_init()`

### global assignments (1)
- global `friend_moto`

## you_are_empty\prototypes\actors\actor_nail.lua

### classes
- class `sv_actor_nail`
- class `cl_actor_nail`

### functions
- `actor_nail:on_init()`
- `sv_actor_nail:register_properties(prop_registry)`
- `sv_actor_nail:on_init()`
- `cl_actor_nail:on_init()`

## you_are_empty\prototypes\actors\actor_nurse.lua

### classes
- class `sv_actor_nurse`
- class `cl_actor_nurse`

### functions
- `actor_nurse:on_init()`
- `sv_actor_nurse:register_properties(prop_registry)`
- `sv_actor_nurse:on_init()`
- `sv_actor_nurse:on_death()`
- `cl_actor_nurse:on_init()`

## you_are_empty\prototypes\actors\actor_pig.lua

### classes
- class `sv_actor_pig`
- class `cl_actor_pig`

### functions
- `actor_pig:on_init()`
- `sv_actor_pig:register_properties(prop_registry)`
- `sv_actor_pig:on_init()`
- `cl_actor_pig:on_init()`

## you_are_empty\prototypes\actors\actor_pig_parent.lua

### classes
- class `sv_actor_pig_parent`
- class `cl_actor_pig_parent`

### functions
- `actor_pig_parent:on_init()`
- `sv_actor_pig_parent:register_properties(prop_registry)`
- `sv_actor_pig_parent:on_init()`
- `sv_actor_pig_parent:death_end()`
- `sv_actor_pig_parent:on_update_attack()`
- `sv_actor_pig_parent:on_death()`
- `cl_actor_pig_parent:on_init()`

### properties (7)
- property `auto_fall_apart`
- property `debris_model`
- property `debris_scattering`
- property `effect`
- property `model_name`
- property `radius`
- property `shape`

## you_are_empty\prototypes\actors\actor_player\actor_player_design.lua

## you_are_empty\prototypes\actors\actor_player\actor_player_hud_ini.lua

### global assignments (3)
- global `actor_ammo_icons_table`
- global `actor_holdable_icon_show_time`
- global `actor_holdable_icons_table`

## you_are_empty\prototypes\actors\actor_player\actor_spawn_props_default.lua

### global assignments (1)
- global `actor_spawn_props_default`

## you_are_empty\prototypes\actors\actor_prima.lua

### classes
- class `sv_actor_prima`
- class `cl_actor_prima`

### functions
- `actor_prima:on_init()`
- `sv_actor_prima:register_properties(prop_registry)`
- `sv_actor_prima:on_init()`
- `cl_actor_prima:on_init()`

## you_are_empty\prototypes\actors\actor_protivogaz.lua

### classes
- class `sv_actor_protivogaz`
- class `cl_actor_protivogaz`

### functions
- `actor_protivogaz:on_init()`
- `sv_actor_protivogaz:register_properties(prop_registry)`
- `sv_actor_protivogaz:on_init()`
- `cl_actor_protivogaz:on_init()`

## you_are_empty\prototypes\actors\actor_rat.lua

### classes
- class `sv_actor_rat`
- class `cl_actor_rat`

### functions
- `actor_rat:on_init()`
- `sv_actor_rat:register_properties(prop_registry)`
- `sv_actor_rat:on_init()`
- `sv_actor_rat:on_death()`
- `cl_actor_rat:on_init()`

### properties (7)
- property `auto_fall_apart`
- property `debris_model`
- property `debris_scattering`
- property `effect`
- property `model_name`
- property `radius`
- property `shape`

## you_are_empty\prototypes\actors\actor_sniper.lua

### classes
- class `sv_actor_sniper`
- class `cl_actor_sniper`

### functions
- `actor_sniper:on_init()`
- `sv_actor_sniper:register_properties(prop_registry)`
- `sv_actor_sniper:on_init()`
- `cl_actor_sniper:on_init()`

## you_are_empty\prototypes\actors\actor_soldier.lua

### classes
- class `sv_actor_soldier`
- class `cl_actor_soldier`

### functions
- `actor_soldier:on_init()`
- `sv_actor_soldier:register_properties(prop_registry)`
- `sv_actor_soldier:on_init()`
- `sv_actor_soldier:on_enter_attack_shot_run()`
- `sv_actor_soldier:on_enter_reload()`
- `sv_actor_soldier:on_update_reload()`
- `sv_actor_soldier:on_enter_pain()`
- `sv_actor_soldier:on_enter_transition()`
- `sv_actor_soldier:on_update_transition()`
- `cl_actor_soldier:on_init()`

## you_are_empty\prototypes\actors\actor_sportsman.lua

### classes
- class `sv_actor_sportsman`
- class `cl_actor_sportsman`

### functions
- `actor_sportsman:on_init()`
- `sv_actor_sportsman:register_properties(prop_registry)`
- `sv_actor_sportsman:on_init()`
- `cl_actor_sportsman:on_init()`

## you_are_empty\prototypes\actors\actor_stalevar.lua

### classes
- class `sv_actor_stalevar`
- class `cl_actor_stalevar`

### functions
- `actor_stalevar:on_init()`
- `sv_actor_stalevar:register_properties(prop_registry)`
- `sv_actor_stalevar:on_init()`
- `cl_actor_stalevar:on_init()`

## you_are_empty\prototypes\actors\actor_veslo.lua

### classes
- class `sv_actor_veslo`
- class `cl_actor_veslo`

### functions
- `actor_veslo:on_init()`
- `sv_actor_veslo:register_properties(prop_registry)`
- `sv_actor_veslo:on_init()`
- `sv_actor_veslo:on_enter_attack_jump_land()`
- `cl_actor_veslo:on_init()`

## you_are_empty\prototypes\actors\actor_vodolaz.lua

### classes
- class `sv_actor_vodolaz`
- class `cl_actor_vodolaz`

### functions
- `actor_vodolaz:on_init()`
- `sv_actor_vodolaz:register_properties(prop_registry)`
- `sv_actor_vodolaz:on_init()`
- `cl_actor_vodolaz:on_init()`

## you_are_empty\prototypes\actors\actor_worker.lua

### classes
- class `sv_actor_worker`
- class `cl_actor_worker`

### functions
- `actor_worker:on_init()`
- `sv_actor_worker:register_properties(prop_registry)`
- `sv_actor_worker:on_init()`
- `cl_actor_worker:on_init()`

## you_are_empty\prototypes\actors\actor_zhlob.lua

### classes
- class `sv_actor_zhlob`
- class `cl_actor_zhlob`

### functions
- `actor_zhlob:on_init()`
- `sv_actor_zhlob:register_properties(prop_registry)`
- `sv_actor_zhlob:on_init()`
- `cl_actor_zhlob:on_init()`

## you_are_empty\prototypes\actors\design\actor_balerun_design.lua

### global assignments (1)
- global `actor_balerun`

## you_are_empty\prototypes\actors\design\actor_budyonovets_design.lua

### global assignments (2)
- global `actor_budyonovets_controller`
- global `actor_budyonovets`

## you_are_empty\prototypes\actors\design\actor_bumper_design.lua

### global assignments (1)
- global `actor_bumper`

## you_are_empty\prototypes\actors\design\actor_butcher_design.lua

### global assignments (1)
- global `actor_butcher`

## you_are_empty\prototypes\actors\design\actor_ded_design.lua

### global assignments (1)
- global `actor_ded`

## you_are_empty\prototypes\actors\design\actor_dog_design.lua

### global assignments (1)
- global `actor_dog`

## you_are_empty\prototypes\actors\design\actor_electro_design.lua

### global assignments (2)
- global `actor_electro_damage_k`
- global `actor_electro`

## you_are_empty\prototypes\actors\design\actor_fireman_design.lua

### global assignments (1)
- global `actor_fireman`

## you_are_empty\prototypes\actors\design\actor_flamethrower_design.lua

### global assignments (1)
- global `actor_flamethrower`

## you_are_empty\prototypes\actors\design\actor_gomnoed_design.lua

### global assignments (1)
- global `actor_gomnoed`

## you_are_empty\prototypes\actors\design\actor_hen_design.lua

### global assignments (1)
- global `actor_hen`

## you_are_empty\prototypes\actors\design\actor_karl_design.lua

### global assignments (1)
- global `actor_karl`

## you_are_empty\prototypes\actors\design\actor_kolhoz_design.lua

### global assignments (1)
- global `actor_kolhoz`

## you_are_empty\prototypes\actors\design\actor_kulibin_design.lua

### global assignments (1)
- global `actor_kulibin`

## you_are_empty\prototypes\actors\design\actor_madman_design.lua

### global assignments (1)
- global `actor_madman`

## you_are_empty\prototypes\actors\design\actor_moto_design.lua

### global assignments (1)
- global `actor_moto`

## you_are_empty\prototypes\actors\design\actor_nail_design.lua

### global assignments (1)
- global `actor_nail`

## you_are_empty\prototypes\actors\design\actor_nurse_design.lua

### global assignments (1)
- global `actor_nurse`

## you_are_empty\prototypes\actors\design\actor_pig_design.lua

### global assignments (1)
- global `actor_pig`

## you_are_empty\prototypes\actors\design\actor_pig_parent_design.lua

### global assignments (1)
- global `actor_pig_parent`

## you_are_empty\prototypes\actors\design\actor_prima_design.lua

### global assignments (1)
- global `actor_prima`

## you_are_empty\prototypes\actors\design\actor_protivogaz_design.lua

### global assignments (1)
- global `actor_protivogaz`

## you_are_empty\prototypes\actors\design\actor_rat_design.lua

### global assignments (1)
- global `actor_rat`

## you_are_empty\prototypes\actors\design\actor_sniper_design.lua

### global assignments (1)
- global `actor_sniper`

## you_are_empty\prototypes\actors\design\actor_soldier_design.lua

### global assignments (1)
- global `actor_soldier`

## you_are_empty\prototypes\actors\design\actor_sportsman_design.lua

### global assignments (1)
- global `actor_sportsman`

## you_are_empty\prototypes\actors\design\actor_stalevar_design.lua

### global assignments (1)
- global `actor_stalevar`

## you_are_empty\prototypes\actors\design\actor_veslo_design.lua

### global assignments (1)
- global `actor_veslo`

## you_are_empty\prototypes\actors\design\actor_vodolaz_design.lua

### global assignments (1)
- global `actor_vodolaz`

## you_are_empty\prototypes\actors\design\actor_worker_design.lua

### global assignments (1)
- global `actor_worker`

## you_are_empty\prototypes\actors\design\actor_zhlob_design.lua

### global assignments (1)
- global `actor_zhlob`

## you_are_empty\prototypes\ammos\ammo_bottle.lua

### classes
- class `sv_ammo_bottle`
- class `cl_ammo_bottle`

### functions
- `sv_ammo_bottle:on_init()`
- `sv_ammo_bottle:on_damage_limit()`

### properties (8)
- property `auto_fall_apart`
- property `damage_limit`
- property `damage_type`
- property `damage`
- property `destroy_after_explosion`
- property `effect`
- property `force`
- property `radius`

### global assignments (1)
- global `ammo_bottle`

## you_are_empty\prototypes\ammos\ammo_grenade.lua

### classes
- class `sv_ammo_grenade`
- class `cl_ammo_grenade`

### global assignments (1)
- global `ammo_grenade`

## you_are_empty\prototypes\ammos\ammo_mauzer.lua

### classes
- class `sv_ammo_mauzer`
- class `cl_ammo_mauzer`

### global assignments (1)
- global `ammo_mauzer`

## you_are_empty\prototypes\ammos\ammo_maxim.lua

### classes
- class `sv_ammo_maxim`
- class `cl_ammo_maxim`

### global assignments (1)
- global `ammo_maxim`

## you_are_empty\prototypes\ammos\ammo_missiles_yae.lua

## you_are_empty\prototypes\ammos\ammo_nailgun.lua

### classes
- class `sv_ammo_nailgun`
- class `cl_ammo_nailgun`

### global assignments (1)
- global `ammo_nailgun`

## you_are_empty\prototypes\ammos\ammo_obrez.lua

### classes
- class `sv_ammo_obrez`
- class `cl_ammo_obrez`

### global assignments (1)
- global `ammo_obrez`

## you_are_empty\prototypes\ammos\ammo_obrez_drop.lua

### classes
- class `sv_ammo_obrez_drop`
- class `cl_ammo_obrez_drop`

### global assignments (1)
- global `ammo_obrez_drop`

## you_are_empty\prototypes\ammos\ammo_ppsh.lua

### classes
- class `sv_ammo_ppsh`
- class `cl_ammo_ppsh`

### global assignments (1)
- global `ammo_ppsh`

## you_are_empty\prototypes\ammos\ammo_rifle.lua

### classes
- class `sv_ammo_rifle`
- class `cl_ammo_rifle`

### global assignments (1)
- global `ammo_rifle`

## you_are_empty\prototypes\ammos\ammo_thunder.lua

### classes
- class `sv_ammo_thunder`
- class `cl_ammo_thunder`

### global assignments (1)
- global `ammo_thunder`

## you_are_empty\prototypes\entities_editing_properties.lua

### global assignments (1)
- global `entities_editing_properties`

## you_are_empty\prototypes\items\item_health.lua

### global assignments (6)
- global `health_1`
- global `health_10`
- global `health_100`
- global `health_2`
- global `health_5`
- global `health_50`

## you_are_empty\prototypes\items\items_medikits.lua

### classes
- class `sv_item_medikits`
- class `sv_item_medikit_small`
- class `sv_item_medikit_medium`
- class `sv_item_medikit_large`
- class `cl_item_medikit_small`
- class `cl_item_medikit_medium`
- class `cl_item_medikit_large`

### functions
- `sv_item_medikits:register_properties(prop_registry)`
- `sv_item_medikit_small:register_properties(prop_registry)`
- `sv_item_medikit_medium:register_properties(prop_registry)`
- `sv_item_medikit_large:register_properties(prop_registry)`

### properties (11)
- property `auto_fall_apart`
- property `damage_level`
- property `damage_limit`
- property `debris_model`
- property `debris_scattering`
- property `health_points`
- property `mass`
- property `material_default`
- property `model_name`
- property `pp_on_take`
- property `sound_on_take`

### global assignments (3)
- global `item_medikit_large`
- global `item_medikit_medium`
- global `item_medikit_small`

## you_are_empty\prototypes\prototypes_you_are_empty.lua

### global assignments (1)
- global `prototypes`

## you_are_empty\prototypes\weapons\weapon_bottle.lua

### classes
- class `sv_weapon_bottle`
- class `cl_weapon_bottle`

### functions
- `weapon_bottle:on_init()`
- `sv_weapon_bottle:register_properties(prop_registry)`
- `sv_weapon_bottle:on_init()`
- `sv_weapon_bottle:on_damage_limit()`
- `sv_weapon_bottle:on_update_fire_start()`
- `sv_weapon_bottle:on_enter_fire_lift()`
- `sv_weapon_bottle:on_update_fire_lift()`
- `sv_weapon_bottle:on_enter_fire_finish()`
- `cl_weapon_bottle:on_init()`

### properties (8)
- property `auto_fall_apart`
- property `damage_limit`
- property `damage_type`
- property `damage`
- property `destroy_after_explosion`
- property `effect`
- property `force`
- property `radius`

### global assignments (1)
- global `weapon_bottle`

## you_are_empty\prototypes\weapons\weapon_grenade.lua

### classes
- class `sv_weapon_grenade`
- class `cl_weapon_grenade`

### functions
- `weapon_grenade:on_init()`
- `sv_weapon_grenade:register_properties(prop_registry)`
- `sv_weapon_grenade:on_init()`
- `cl_weapon_grenade:on_init()`

### global assignments (1)
- global `weapon_grenade`

## you_are_empty\prototypes\weapons\weapon_machinegun.lua

### classes
- class `sv_weapon_machinegun`
- class `cl_weapon_machinegun`

### functions
- `weapon_machinegun:on_init()`
- `sv_weapon_machinegun:register_properties(prop_registry)`
- `sv_weapon_machinegun:on_init()`
- `sv_weapon_machinegun:event_lever1_up()`
- `sv_weapon_machinegun:on_enter_fire()`
- `sv_weapon_machinegun:on_update_fire_finish()`
- `cl_weapon_machinegun:on_init()`

### global assignments (1)
- global `weapon_machinegun`

## you_are_empty\prototypes\weapons\weapon_mauzer.lua

### classes
- class `sv_weapon_mauzer`
- class `cl_weapon_mauzer`

### functions
- `weapon_mauzer:on_init()`
- `sv_weapon_mauzer:register_properties(prop_registry)`
- `sv_weapon_mauzer:on_init()`
- `sv_weapon_mauzer:on_enter_fire()`
- `sv_weapon_mauzer:on_enter_fire_finish()`
- `cl_weapon_mauzer:on_init()`
- `cl_weapon_mauzer:on_enter_zoom_in()`
- `cl_weapon_mauzer:on_enter_zoom_out()`

### global assignments (1)
- global `weapon_mauzer`

## you_are_empty\prototypes\weapons\weapon_maxim.lua

### classes
- class `sv_weapon_maxim`
- class `cl_weapon_maxim`

### functions
- `weapon_maxim:on_init()`
- `sv_weapon_maxim:register_properties(prop_registry)`
- `sv_weapon_maxim:on_init()`
- `sv_weapon_maxim:event_lever1_down()`
- `sv_weapon_maxim:event_lever1_up()`
- `sv_weapon_maxim:event_lever2_down()`
- `sv_weapon_maxim:on_enter_idle()`
- `sv_weapon_maxim:event_reload()`
- `sv_weapon_maxim:on_enter_reload()`
- `sv_weapon_maxim:on_update_reload()`
- `sv_weapon_maxim:on_enter_fire_finish()`
- `sv_weapon_maxim:on_update_fire_finish()`
- `sv_weapon_maxim:on_enter_zoom_in()`
- `sv_weapon_maxim:on_enter_zoom_out()`
- `sv_weapon_maxim:on_update_zoom_in()`
- `sv_weapon_maxim:on_enter_hide()`
- `cl_weapon_maxim:on_init()`

### properties (2)
- property `block_movement_flags`
- property `block_movement`

### global assignments (1)
- global `weapon_maxim`

## you_are_empty\prototypes\weapons\weapon_nailgun.lua

### classes
- class `sv_weapon_nailgun`
- class `cl_weapon_nailgun`

### functions
- `weapon_nailgun:on_init()`
- `sv_weapon_nailgun:register_properties(prop_registry)`
- `sv_weapon_nailgun:on_init()`
- `cl_weapon_nailgun:on_init()`

### global assignments (1)
- global `weapon_nailgun`

## you_are_empty\prototypes\weapons\weapon_obrez.lua

### classes
- class `sv_weapon_obrez`
- class `cl_weapon_obrez`

### functions
- `weapon_obrez:on_init()`
- `sv_weapon_obrez:register_properties(prop_registry)`
- `sv_weapon_obrez:on_init()`
- `sv_weapon_obrez:on_event(event_id, event)`
- `sv_weapon_obrez:set_shoot_params(shoot_type)`
- `sv_weapon_obrez:event_lever1_down()`
- `sv_weapon_obrez:event_lever2_down()`
- `sv_weapon_obrez:on_enter_fire()`
- `sv_weapon_obrez:on_enter_fire_finish()`
- `sv_weapon_obrez:on_update_fire_finish()`
- `cl_weapon_obrez:on_init()`

### global assignments (1)
- global `weapon_obrez`

## you_are_empty\prototypes\weapons\weapon_rifle.lua

### classes
- class `sv_weapon_rifle`
- class `cl_weapon_rifle`

### functions
- `weapon_rifle:on_init()`
- `sv_weapon_rifle:register_properties(prop_registry)`
- `sv_weapon_rifle:on_init()`
- `sv_weapon_rifle:event_lever1_down()`
- `sv_weapon_rifle:event_lever2_down()`
- `sv_weapon_rifle:on_enter_fire()`
- `sv_weapon_rifle:on_update_fire()`
- `sv_weapon_rifle:on_enter_fire_finish()`
- `cl_weapon_rifle:on_init()`

### global assignments (1)
- global `weapon_rifle`

## you_are_empty\prototypes\weapons\weapon_rifle_sniper.lua

### classes
- class `sv_weapon_rifle_sniper`
- class `cl_weapon_rifle_sniper`

### functions
- `weapon_rifle_sniper:on_init()`
- `sv_weapon_rifle_sniper:register_properties(prop_registry)`
- `sv_weapon_rifle_sniper:on_init()`
- `sv_weapon_rifle_sniper:on_update_zoom_in()`
- `sv_weapon_rifle_sniper:on_enter_zoom_out()`
- `sv_weapon_rifle_sniper:on_enter_fire_finish()`
- `sv_weapon_rifle_sniper:on_update_fire_finish()`
- `cl_weapon_rifle_sniper:on_init()`
- `cl_weapon_rifle_sniper:on_enter_zoom_in()`
- `cl_weapon_rifle_sniper:on_enter_zoom_out()`
- `cl_weapon_rifle_sniper:on_enter_hide()`

### global assignments (1)
- global `weapon_rifle_sniper`

## you_are_empty\prototypes\weapons\weapon_spanner.lua

### classes
- class `sv_weapon_spanner`
- class `cl_weapon_spanner`

### functions
- `weapon_spanner:on_init()`
- `sv_weapon_spanner:register_properties(prop_registry)`
- `sv_weapon_spanner:on_init()`
- `sv_weapon_spanner:event_reload()`
- `sv_weapon_spanner:event_lever1_down()`
- `sv_weapon_spanner:on_enter_fire()`
- `sv_weapon_spanner:on_update_fire()`
- `sv_weapon_spanner:on_enter_fire_finish()`
- `sv_weapon_spanner:on_update_fire_finish()`
- `sv_weapon_spanner:on_selected()`
- `sv_weapon_spanner:on_deselected()`
- `cl_weapon_spanner:on_init()`
- `cl_weapon_spanner:on_selected()`
- `cl_weapon_spanner:on_deselected()`

### global assignments (1)
- global `weapon_spanner`

## you_are_empty\prototypes\weapons\weapon_thunder.lua

### classes
- class `sv_weapon_thunder`
- class `cl_weapon_thunder`

### functions
- `weapon_thunder:on_init()`
- `sv_weapon_thunder:register_properties(prop_registry)`
- `sv_weapon_thunder:on_init()`
- `sv_weapon_thunder:event_lever1_up()`
- `sv_weapon_thunder:event_lever2_down()`
- `sv_weapon_thunder:event_lever2_up()`
- `sv_weapon_thunder:on_enter_fire()`
- `sv_weapon_thunder:on_enter_fire_finish()`
- `sv_weapon_thunder:on_update_fire_finish()`
- `cl_weapon_thunder:on_init()`

### global assignments (1)
- global `weapon_thunder`

## you_are_empty\prototypes\weapons\weapon_thunder_fire.lua

### classes
- class `sv_weapon_thunder_fire`
- class `cl_weapon_thunder_fire`

### functions
- `weapon_thunder_fire:on_init()`
- `sv_weapon_thunder_fire:register_properties(prop_registry)`
- `sv_weapon_thunder_fire:on_init()`
- `sv_weapon_thunder_fire:event_lever1_down()`
- `sv_weapon_thunder_fire:on_selected()`
- `sv_weapon_thunder_fire:on_deselected()`
- `sv_weapon_thunder_fire:event_lever1_up()`
- `sv_weapon_thunder_fire:event_lever2_down()`
- `sv_weapon_thunder_fire:on_enter_fire()`
- `sv_weapon_thunder_fire:on_enter_fire_finish()`
- `sv_weapon_thunder_fire:on_update_fire_finish()`
- `sv_weapon_thunder_fire:on_shutdown()`
- `cl_weapon_thunder_fire:on_init()`

### global assignments (1)
- global `weapon_thunder_fire`

## you_are_empty\scripts_for_concrete_game.lua

## you_are_empty\scripts_you_are_empty.lua

### global assignments (2)
- global `ai_attack_disable`
- global `ai_thinking_disable`

## you_are_empty\trainer\probe.lua

### global assignments (7)
- global `trainer_bind_last`
- global `trainer_bind_names`
- global `trainer_cl_frames`
- global `trainer_hud_ref`
- global `trainer_hud_replaced`
- global `trainer_menu_node`
- global `trainer_sv_frames`

## you_are_empty\trainer\trainer.lua

### properties (1)
- property `loaded_ammo`

### global assignments (16)
- global `trainer_cl_hud_ref`
- global `trainer_cl_lines`
- global `trainer_cl_menu_nodes`
- global `trainer_cvar_ammo`
- global `trainer_cvar_easy`
- global `trainer_cvar_freeze`
- global `trainer_cvar_give`
- global `trainer_cvar_god`
- global `trainer_cvar_kill`
- global `trainer_cvar_menu`
- global `trainer_cvar_speed`
- global `trainer_cvar_sprint`
- global `trainer_enemies`
- global `trainer_speed_props`
- global `trainer_sv_classes`
- global `trainer_weapon_names`

## you_are_empty\ui\fonts.lua

## you_are_empty\ui\ui_info_messages.lua

### global assignments (1)
- global `ui_info_messages`

## you_are_empty\ui\ui_ini.lua

### global assignments (5)
- global `aspect_ratio_correction_ui_tab_control`
- global `aspect_ratio_correction`
- global `aspect_ratio`
- global `ui_windows_ini`
- global `window_width`

## you_are_empty\ui\ui_ini_base.lua

### global assignments (1)
- global `ui_windows_ini`

## you_are_empty\ui\ui_keyboard_bindings.lua

### global assignments (1)
- global `ui_keyboard_bindings`

## you_are_empty\ui\ui_material_presets.lua

### global assignments (1)
- global `ui_material_presets`

## you_are_empty\ui\ui_options_presets.lua

### global assignments (1)
- global `options_presets`

