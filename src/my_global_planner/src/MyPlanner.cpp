#include "my_global_planner/MyPlanner.h"
#include <pluginlib/class_list_macros.h>

namespace my_global_planner {
MyPlanner::MyPlanner() {}
MyPlanner::MyPlanner(std::string name, costmap_2d::Costmap2DROS* ros) { initialize(name, ros); }

void MyPlanner::initialize(std::string name, costmap_2d::Costmap2DROS* ros) {
  if (initialized_) return;
  costmap_ros_ = ros;
  costmap_ = costmap_ros_->getCostmap();
  // 파라미터 읽기 등 초기화
  initialized_ = true;
}

bool MyPlanner::makePlan(const geometry_msgs::PoseStamped& start,
                         const geometry_msgs::PoseStamped& goal,
                         std::vector<geometry_msgs::PoseStamped>& plan) {
  plan.clear();
  if (!initialized_) return false;

  // TODO: 여기에 A*/Theta*/D* Lite/PRM/RRT 등 구현
  // 예시로: start->goal 직선 경로(충돌 체크는 생략)
  geometry_msgs::PoseStamped p = start;
  plan.push_back(p);
  plan.push_back(goal);
  return true;
}
} // namespace

PLUGINLIB_EXPORT_CLASS(my_global_planner::MyPlanner, nav_core::BaseGlobalPlanner)

