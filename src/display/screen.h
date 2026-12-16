#pragma once
#include "../data.h"

namespace Screen {
  bool init();
  void draw(const SensorData& d);
}