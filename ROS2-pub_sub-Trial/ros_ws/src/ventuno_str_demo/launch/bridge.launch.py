"""Start arduino_proxy first, then stm_sub once the proxy process is up.

    ros2 launch ventuno_str_demo bridge.launch.py
    ros2 launch ventuno_str_demo bridge.launch.py delay:=5.0

`delay` is the number of seconds to wait after arduino_proxy starts before
stm_sub is launched, giving the proxy time to register the MCU topics.
"""
from launch import LaunchDescription
from launch.actions import (DeclareLaunchArgument, LogInfo,
                            RegisterEventHandler, TimerAction)
from launch.event_handlers import OnProcessStart
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    delay = LaunchConfiguration('delay')

    # 1) bridge between the MCU RouterBridge RPC interface and the ROS graph
    proxy = Node(package='arduino_router_ros', executable='arduino_proxy',
                 output='screen')

    # 2) Linux-side subscriber to /stm_sub
    stm_sub = Node(package='ventuno_str_demo', executable='stm_sub',
                   output='screen')

    start_sub_after_proxy = RegisterEventHandler(
        OnProcessStart(
            target_action=proxy,
            on_start=[
                LogInfo(msg='arduino_proxy started; starting stm_sub after delay'),
                TimerAction(period=delay, actions=[stm_sub]),
            ],
        )
    )

    return LaunchDescription([
        DeclareLaunchArgument(
            'delay', default_value='2.0',
            description='Seconds to wait after arduino_proxy starts before launching stm_sub'),
        proxy,
        start_sub_after_proxy,
    ])
