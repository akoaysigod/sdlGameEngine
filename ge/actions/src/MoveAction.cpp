#include "../include/ge/MoveAction.h"

#include "../../nodes/include/ge/Node.h"
#include "../../utils/include/ge/Point.h"

#include <cmath>
#include <iostream>

using namespace ge;

MoveAction::MoveAction(bool isMoveTo,
                       bool isForever,
                       int x,
                       int y,
                       double duration):
  Action(isForever, duration, Easing::linear()),
  isMoveTo(isMoveTo),
  x(x),
  y(y) {}

std::shared_ptr<MoveAction> MoveAction::makeMoveAction(const int &startX,
                                                       const int &startY,
                                                       const int &toX,
                                                       const int &toY,
                                                       const double &speed) {
  auto duration = speed * ge::Point(startX, startY).distance(ge::Point(toX, toY));
  return std::make_shared<MoveAction>(true, false, toX, toY, duration);
}

void MoveAction::run(std::shared_ptr<Node> node, double delta) {
  if (isMoveTo) {
    x = x - node->getX();
    y = y - node->getY();
    isMoveTo = false;
  }

  if (timer == 0.0) {
    sPosX = node->getX();
    sPosY = node->getY();
  }

  // Position from the time *after* this frame's delta. Action::run advances the
  // timer and may mark the action complete (or reset it when forever), so using
  // the pre-advance timer would leave the node one step short of its target.
  moveBy(node, x, y, pointAtTime(timer + delta));

  Action::run(node, delta);
}

void MoveAction::moveBy(std::shared_ptr<Node> node, int x, int y, double progress) {
  node->setX(sPosX + static_cast<int>(std::lround(x * progress)));
  node->setY(sPosY + static_cast<int>(std::lround(y * progress)));
}
