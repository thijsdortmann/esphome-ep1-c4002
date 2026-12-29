#include "operating_mode_select.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include <string>
#include <vector>

namespace esphome {
namespace dfrobot_c4002 {

static const char *const TAG = "dfrobot_c4002.select: ";

// Runs after the C4002 component's setup (LATE priority), so the sensor is initialised.
void C4002Select::setup() {
  this->pref_ = this->make_entity_preference<uint8_t>();
  uint8_t index;
  if (this->pref_.load(&index) && index < 3) {
    this->control(this->options_[index]);
  } else if (this->parent_ && this->parent_->get_out_mode()) {
    // Nothing chosen yet: show the sensor's current mode instead of "unknown".
    uint8_t mode = this->parent_->get_out_mode_select();
    if (mode >= 1 && mode <= 3)
      this->publish_state(this->options_[mode - 1]);
  }
}

void C4002Select::control(const std::string &value) {
  if (this->parent_) {
    for (uint8_t i = 0; i < 3; i++) {
      if (value == options_[i]) {
        ESP_LOGW(TAG, "set output mode to %s", options_[i].c_str());
        if (!this->parent_->set_out_mode((OutMode) (i + 1))) {
          ESP_LOGW(TAG, "set output mode failed");
          return;
        }
        this->pref_.save(&i);
        this->publish_state(value);
      }
    }
  }
}

}  // namespace dfrobot_c4002
}  // namespace esphome
