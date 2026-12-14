"""Subscribe to the number published by the STM32H5 on /stm_sub."""
import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32


class StmSub(Node):
    def __init__(self):
        super().__init__('stm_sub')
        self.create_subscription(Int32, '/stm_sub', self.cb, 10)

    def cb(self, msg):
        parity = 'even (LED on)' if msg.data % 2 == 0 else 'odd (LED off)'
        self.get_logger().info(f'stm_sub: {msg.data} - {parity}')


def main(args=None):
    rclpy.init(args=args)
    node = StmSub()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
