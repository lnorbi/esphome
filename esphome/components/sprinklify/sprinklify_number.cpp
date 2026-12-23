#include "sprinklify_number.h"
#include "esphome/core/log.h"

namespace esphome {
namespace sprinklify {

ESPHOME_LOG_TAG(TAG, "sprinklify.number");

void SprinklifyNumber::setup() {
  float value;

  if (this->restore_value_)
    this->pref_ = this->make_entity_preference<float>();

  if (this->restore_value_ && this->pref_.load(&value)) {
    // Persisted value found — use it.
    ESP_LOGD(TAG, "'%s': Restored value %.3f", LOG_STR_ARG(this->get_log_name()), value);
  } else if (!std::isnan(this->initial_value_)) {
    // No persisted value — fall back to the YAML compile-time default.
    value = this->initial_value_;
    ESP_LOGD(TAG, "'%s': No saved value — using initial value %.3f", LOG_STR_ARG(this->get_log_name()), value);
  } else {
    // No persisted value and no initial value — use min_value as a safe floor.
    value = this->traits.get_min_value();
    ESP_LOGW(TAG, "'%s': No saved or initial value — falling back to min %.3f", LOG_STR_ARG(this->get_log_name()),
             value);
  }

  this->publish_state(value);
}

void SprinklifyNumber::dump_config() {
  LOG_NUMBER("", "Sprinklify Number", this);
  ESP_LOGCONFIG(TAG,
                "  Initial value: %.3f\n"
                "  Restore value: %s",
                this->initial_value_, YESNO(this->restore_value_));
}

void SprinklifyNumber::control(float value) {
  this->publish_state(value);
  if (!this->restore_value_)
    return;
  this->pref_.save(&value);
  ESP_LOGD(TAG, "'%s': Saved value %.3f", LOG_STR_ARG(this->get_log_name()), value);
}

}  // namespace sprinklify
}  // namespace esphome
