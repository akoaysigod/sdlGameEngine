#include "../include/ge/Action.h"

#include <algorithm>
#include <iostream>

using namespace ge;

Action::Action(bool isForever,
               double duration,
               Easing func):
  isForever(isForever),
  duration(duration),
  func(func) {}

// Normalized progress in [0, 1] for the given elapsed time.
double Action::pointAtTime(double elapsed) const {
  if (duration <= 0.0) {
    return 1.0;
  }
  return std::clamp(elapsed / duration, 0.0, 1.0);
  //auto normal = timer / duration;
  //return func.pointAtTime(normal);
}

double Action::getDuration() {
  return duration;
}

void Action::run(std::shared_ptr<Node> node, double delta) {
  timer += delta;

  if (timer >= duration) {
    if (completion) {
      completion();
    }

    if (isForever) {
      timer = 0.0;
    }
    else {
      hasCompleted = true;
    }
  }
}

void Action::setCompletion(ActionCompletion completion) {
  this->completion = completion;
}

bool Action::completed() {
  return hasCompleted;
}
