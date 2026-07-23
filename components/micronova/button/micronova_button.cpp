#include "micronova_button.h"

namespace esphome {
namespace micronova {

void MicroNovaButton::press_action() {
  switch (this->get_function()) {
    case MicroNovaFunctions::STOVE_FUNCTION_CUSTOM:
      for (int i = 0; i < repeat_times_; i++)
      {
        this->micronova_->queue_write_request(this->memory_location_, this->memory_address_, this->memory_data_, this->repeat_delay_);
      }
      break;
    case MicroNovaFunctions::STOVE_FUNCTION_SET_TIME:
    {
      esphome::ESPTime now = this->micronova_->get_time()->now();
      uint16_t year = now.year;
      uint16_t month = now.month;
      uint16_t day_of_month = now.day_of_month;
      uint16_t day_of_week = now.day_of_week;
      uint16_t hour = now.hour;
      uint16_t minute = now.minute;
      uint16_t second = now.second;
      this->micronova_->queue_write_request(0xA0, 0xF8, tima(((day_of_week + 5) % 7) + 1));
      this->micronova_->queue_write_request(0xA0, 0xF9, tima(hour));
      this->micronova_->queue_write_request(0xA0, 0xFA, tima(minute));
      this->micronova_->queue_write_request(0xA0, 0xFB, tima(day_of_month));
      this->micronova_->queue_write_request(0xA0, 0xFC, tima(month));
      this->micronova_->queue_write_request(0xA0, 0xFD, tima(year - 2000));
      break;
    }
    default:
      break;
  }
  this->micronova_->update();
}

}  // namespace micronova
}  // namespace esphome
