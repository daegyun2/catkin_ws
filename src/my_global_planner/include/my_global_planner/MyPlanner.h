#pragma once
#include <nav_core/base_global_planner.h>
#include <costmap_2d/costmap_2d_ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <nav_msgs/Path.h>

namespace my_global_planner {
class MyPlanner : public nav_core::BaseGlobalPlanner {
public:
  MyPlanner();
  MyPlanner(std::string name, costmap_2d::Costmap2DROS* costmap_ros);
  void initialize(std::string name, costmap_2d::Costmap2DROS* costmap_ros) override;
  bool makePlan(const geometry_msgs::PoseStamped& start,
                const geometry_msgs::PoseStamped& goal,
                std::vector<geometry_msgs::PoseStamped>& plan) override;
private:
  bool initialized_{false};
  costmap_2d::Costmap2D* costmap_{nullptr};
  costmap_2d::Costmap2DROS* costmap_ros_{nullptr};
};
} // namespace my_global_planner
