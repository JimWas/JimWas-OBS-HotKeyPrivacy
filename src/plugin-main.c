#include <obs-module.h>
#include <obs-frontend-api.h>
#include <stdbool.h>
#include <string.h>

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("jimwas-hotkey-privacy", "en-US")

static obs_hotkey_id privacy_hotkey_id = OBS_INVALID_HOTKEY_ID;
static bool privacy_enabled = false;

static bool is_privacy_target_source(const char *id)
{
    if (!id)
        return false;

    return strcmp(id, "screen_capture") == 0 ||
           strcmp(id, "display_capture") == 0 ||
           strcmp(id, "window_capture") == 0 ||
           strcmp(id, "macos-avcapture") == 0 ||
           strcmp(id, "macos-avcapture-fast") == 0 ||
           strcmp(id, "av_capture_input") == 0 ||
           strcmp(id, "av_capture_input_v2") == 0;
}

static bool set_capture_visibility_cb(obs_scene_t *scene,
                                      obs_sceneitem_t *item,
                                      void *param)
{
    UNUSED_PARAMETER(scene);
    bool hide = *(const bool *)param;

    obs_source_t *source = obs_sceneitem_get_source(item);
    if (!source)
        return true;

    const char *id = obs_source_get_id(source);
    if (is_privacy_target_source(id)) {
        obs_sceneitem_set_visible(item, !hide);
    }

    return true;
}

static bool is_audio_input_source(const char *id)
{
    if (!id)
        return false;

    return strcmp(id, "coreaudio_input_capture") == 0;
}

static bool mute_audio_input_cb(void *param, obs_source_t *source)
{
    bool mute = *(const bool *)param;
    const char *id = obs_source_get_id(source);

    if (is_audio_input_source(id)) {
        obs_source_set_muted(source, mute);
    }

    return true;
}

static void apply_privacy_to_all_scenes(bool hide)
{
    struct obs_frontend_source_list scenes = {0};
    obs_frontend_get_scenes(&scenes);

    for (size_t i = 0; i < scenes.sources.num; i++) {
        obs_source_t *scene_source = scenes.sources.array[i];
        obs_scene_t *scene = obs_scene_from_source(scene_source);
        if (scene) {
            obs_scene_enum_items(scene, set_capture_visibility_cb, &hide);
        }
    }

    obs_frontend_source_list_free(&scenes);

    /* Also mute/unmute all macOS microphones (Mic/Aux & Audio Input Capture). */
    obs_enum_sources(mute_audio_input_cb, &hide);
}

static void on_privacy_hotkey(void *data,
                              obs_hotkey_id id,
                              obs_hotkey_t *hotkey,
                              bool pressed)
{
    UNUSED_PARAMETER(data);
    UNUSED_PARAMETER(id);
    UNUSED_PARAMETER(hotkey);

    if (!pressed)
        return;

    privacy_enabled = !privacy_enabled;
    apply_privacy_to_all_scenes(privacy_enabled);

    blog(LOG_INFO, "[jimwas-hotkey-privacy] Privacy mode %s",
         privacy_enabled ? "ENABLED (capture sources hidden)"
                         : "DISABLED (capture sources visible)");
}

static void on_save_load(obs_data_t *save_data, bool saving, void *private_data)
{
    UNUSED_PARAMETER(private_data);

    if (saving) {
        obs_data_array_t *array = obs_hotkey_save(privacy_hotkey_id);
        obs_data_set_array(save_data, "jimwas_privacy_hotkey", array);
        obs_data_array_release(array);
    } else {
        obs_data_array_t *array =
            obs_data_get_array(save_data, "jimwas_privacy_hotkey");
        obs_hotkey_load(privacy_hotkey_id, array);
        obs_data_array_release(array);
    }
}

bool obs_module_load(void)
{
    privacy_hotkey_id = obs_hotkey_register_frontend(
        "jimwas_privacy.toggle",
        obs_module_text("PrivacyHotkey.Toggle"),
        on_privacy_hotkey,
        NULL);

    obs_frontend_add_save_callback(on_save_load, NULL);

    blog(LOG_INFO, "[jimwas-hotkey-privacy] Plugin loaded (version %s)",
         PLUGIN_VERSION);
    return true;
}

void obs_module_unload(void)
{
    obs_frontend_remove_save_callback(on_save_load, NULL);

    if (privacy_hotkey_id != OBS_INVALID_HOTKEY_ID) {
        obs_hotkey_unregister(privacy_hotkey_id);
        privacy_hotkey_id = OBS_INVALID_HOTKEY_ID;
    }

    blog(LOG_INFO, "[jimwas-hotkey-privacy] Plugin unloaded");
}
