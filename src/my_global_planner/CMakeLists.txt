cmake_minimum_required(VERSION 3.0.2)
project(my_global_planner)

# 1) C++ 표준
add_compile_options(-std=c++14)  # Noetic은 c++14 무난

find_package(catkin REQUIRED COMPONENTS
  costmap_2d
  geometry_msgs
  nav_core
  nav_msgs
  pluginlib
  roscpp
  tf
)

# 2) catkin_package: 헤더/라이브러리/의존성 명시
catkin_package(
  INCLUDE_DIRS include
  LIBRARIES my_global_planner
  CATKIN_DEPENDS costmap_2d geometry_msgs nav_core nav_msgs pluginlib roscpp tf
)

# 3) 헤더 경로 추가
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

# 4) 공유 라이브러리(플러그인) 타겟 생성
#    소스 파일 경로는 너의 실제 파일명/경로에 맞춰 수정
add_library(my_global_planner
  src/MyPlanner.cpp
)

# 5) 빌드 의존 & 링크
add_dependencies(my_global_planner ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(my_global_planner ${catkin_LIBRARIES})

# 6) 설치 규칙
#    (A) 라이브러리
install(TARGETS my_global_planner
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_GLOBAL_BIN_DESTINATION}
)

#    (B) 헤더
install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
  FILES_MATCHING PATTERN "*.h"
)

#    (C) pluginlib 등록 XML
install(FILES
  my_global_planner_plugins.xml
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)
