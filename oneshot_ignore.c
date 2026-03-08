#include "oneshot_ignore.h"

// These store the state of the oneshot mods and layers while an ignored key is
// being pressed.

static uint8_t oneshot_mod_state = 0;
static uint8_t oneshot_layer_state = 0;

// Temporarily remove the oneshot mod and layer state if an ignored key is
// pressed and restore them again after the ignored key is released.

bool process_record_oneshot_ignore(uint16_t keycode, keyrecord_t *record) {
  if (is_oneshot_ignored_key(keycode)) {
    if (record->event.pressed) {

      // Store the current oneshot mod and layer state when the ignored key is
      // pressed, then clear them both.

      oneshot_mod_state = get_oneshot_mods();
      oneshot_layer_state = get_oneshot_layers();
      clear_oneshot_mods()
      reset_oneshot_layer();
    } else {

      // Restore the oneshot mods.

      set_oneshot_mods(oneshot_mod_state);
      oneshot_mod_state = 0;

      // Restore the oneshot layer. Both the key down and key up action to set the
      // oneshot layer have to be performed here so that the layer is active for
      // the next key press.

      set_oneshot_layer(oneshot_layer_state, ONESHOT_START);
      clear_oneshot_layer_state(ONESHOT_PRESSED);
      oneshot_layer_state = 0;
    }
  }

  // Always return true as this process_...() function does not issue keys.

  return true;
}

// User overridable function that returns true if oneshot mods and layers should
// not affect the given key. By default, all mod-tap, layer-tap and oneshot mod
// keys are ignored.

__attribute__((weak)) bool is_oneshot_ignored_key(uint16_t keycode) {

  // Ignore mod-tap and layer-tap keys.

  if (IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode))
    return true;

  // Ignore other oneshot mod keys.

  if (IS_QK_ONE_SHOT_MOD(keycode))
    return true;

  // Otherwise keep the oneshot mods and layers in place for this key.

  return false;
}
