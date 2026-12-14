#!/usr/bin/env bash
# One command: flash the STM32H5 sketch, build the ROS 2 package, launch the Linux side.
#
#   ./run.sh                 flash MCU + build + launch
#   ./run.sh --skip-flash    reuse the sketch already on the MCU
#   ./run.sh --skip-build    skip colcon build
#   DELAY=5.0 ./run.sh       seconds between arduino_proxy and stm_sub start
#   ROS_SETUP=/opt/ros/<distro>/setup.bash ./run.sh
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROS_SETUP="${ROS_SETUP:-/opt/ros/lyrical/setup.bash}"
DELAY="${DELAY:-2.0}"
FLASH=1
BUILD=1

for arg in "$@"; do
  case "$arg" in
    --skip-flash) FLASH=0 ;;
    --skip-build) BUILD=0 ;;
    -h|--help) sed -n '2,9p' "$0"; exit 0 ;;
    *) echo "unknown option: $arg" >&2; exit 2 ;;
  esac
done

# ---- 1. MCU: compile + upload (sketch starts running after upload) ----
if [ "$FLASH" -eq 1 ]; then
  LIB="$HERE/q_ros_str/libs/Arduino_RouterBridge_ROS"
  if [ ! -d "$LIB" ]; then
    echo ">> cloning Arduino_RouterBridge_ROS into q_ros_str/libs"
    git clone https://github.com/arduino-libraries/Arduino_RouterBridge_ROS "$LIB"
  fi
  echo ">> compiling and uploading sketch"
  ( cd "$HERE/q_ros_str/sketch" \
    && arduino-cli compile --profile default . \
    && arduino-cli upload  --profile default . )
fi

if ! systemctl is-active --quiet arduino-router 2>/dev/null; then
  echo "!! arduino-router.service is not active; the MCU topics will not appear" >&2
fi

# ---- 2. MPU: build and launch ROS 2 ----
# ROS setup scripts reference unset variables, so relax -u while sourcing
set +u
# shellcheck disable=SC1090
source "$ROS_SETUP"
if [ "$BUILD" -eq 1 ]; then
  echo ">> colcon build"
  ( cd "$HERE/ros_ws" && colcon build --packages-select ventuno_str_demo --symlink-install )
fi
# shellcheck disable=SC1091
source "$HERE/ros_ws/install/setup.bash"
set -u

echo ">> launching (arduino_proxy, then stm_sub after ${DELAY}s); Ctrl-C to stop"
exec ros2 launch ventuno_str_demo bridge.launch.py "delay:=${DELAY}"
