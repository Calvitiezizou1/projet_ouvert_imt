#pragma once

namespace Gesture {
  bool init();     // true si le capteur répond
  void update();   // lit le capteur et met à jour data
}