"""Launch only the Linux-side subscriber.

Use this when arduino_proxy is already running (separate terminal/service).
For proxy + subscriber together use bridge.launch.py.
"""
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(package='ventuno_str_demo', executable='stm_sub',
             name='stm_sub', output='screen'),
    ])
