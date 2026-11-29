#include "../include/ge/SequenceAction.h"

using namespace ge;

SequenceAction::SequenceAction(std::vector<std::shared_ptr<Action>> &actions, double duration):
  Action(false, duration, Easing::linear()),
  actions(actions) {}

std::shared_ptr<SequenceAction> SequenceAction::init(std::vector<std::shared_ptr<Action>> &actions) {
  double duration = 0.0;
  for (auto &action: actions) {
    duration += action->getDuration();
  }
  return std::make_shared<SequenceAction>(actions, duration);
}

// Completion is driven by the children rather than the summed duration: the
// summed duration can run out before the last child has finished, which cut
// the final action short.
void SequenceAction::run(std::shared_ptr<Node> node, double delta) {
  if (currentAction < actions.size()) {
    actions[currentAction]->run(node, delta);
    if (actions[currentAction]->completed()) {
      currentAction += 1;
    }
  }

  if (currentAction >= actions.size() && !hasCompleted) {
    hasCompleted = true;
    if (completion) {
      completion();
    }
  }
}
