# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "data_process: 2 messages, 0 services")

set(MSG_I_FLAGS "-Idata_process:/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg;-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(data_process_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_custom_target(_data_process_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "data_process" "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" "std_msgs/Header:data_process/PandarPacket"
)

get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_custom_target(_data_process_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "data_process" "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages
_generate_msg_cpp(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarPacket.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/data_process
)
_generate_msg_cpp(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/data_process
)

### Generating Services

### Generating Module File
_generate_module_cpp(data_process
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/data_process
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(data_process_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(data_process_generate_messages data_process_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_dependencies(data_process_generate_messages_cpp _data_process_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_dependencies(data_process_generate_messages_cpp _data_process_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(data_process_gencpp)
add_dependencies(data_process_gencpp data_process_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS data_process_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages
_generate_msg_eus(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarPacket.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/data_process
)
_generate_msg_eus(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/data_process
)

### Generating Services

### Generating Module File
_generate_module_eus(data_process
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/data_process
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(data_process_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(data_process_generate_messages data_process_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_dependencies(data_process_generate_messages_eus _data_process_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_dependencies(data_process_generate_messages_eus _data_process_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(data_process_geneus)
add_dependencies(data_process_geneus data_process_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS data_process_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages
_generate_msg_lisp(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarPacket.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/data_process
)
_generate_msg_lisp(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/data_process
)

### Generating Services

### Generating Module File
_generate_module_lisp(data_process
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/data_process
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(data_process_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(data_process_generate_messages data_process_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_dependencies(data_process_generate_messages_lisp _data_process_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_dependencies(data_process_generate_messages_lisp _data_process_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(data_process_genlisp)
add_dependencies(data_process_genlisp data_process_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS data_process_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages
_generate_msg_nodejs(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarPacket.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/data_process
)
_generate_msg_nodejs(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/data_process
)

### Generating Services

### Generating Module File
_generate_module_nodejs(data_process
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/data_process
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(data_process_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(data_process_generate_messages data_process_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_dependencies(data_process_generate_messages_nodejs _data_process_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_dependencies(data_process_generate_messages_nodejs _data_process_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(data_process_gennodejs)
add_dependencies(data_process_gennodejs data_process_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS data_process_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages
_generate_msg_py(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarPacket.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process
)
_generate_msg_py(data_process
  "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process
)

### Generating Services

### Generating Module File
_generate_module_py(data_process
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(data_process_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(data_process_generate_messages data_process_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/PandarScan.msg" NAME_WE)
add_dependencies(data_process_generate_messages_py _data_process_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/hanjiayi/HesaiLiDAR_ws/src/data_process/msg/MotorMessage.msg" NAME_WE)
add_dependencies(data_process_generate_messages_py _data_process_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(data_process_genpy)
add_dependencies(data_process_genpy data_process_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS data_process_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/data_process)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/data_process
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(data_process_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/data_process)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/data_process
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(data_process_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/data_process)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/data_process
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(data_process_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/data_process)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/data_process
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(data_process_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/data_process
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(data_process_generate_messages_py std_msgs_generate_messages_py)
endif()
