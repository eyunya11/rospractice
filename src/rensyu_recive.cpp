#include <iostream>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using std::placeholders::_1;

class rensyuRecive : public rclcpp::Node
{
public:
  rensyuRecive()
  : Node("rensyu_receiver")
  {
    subscription_ = this->create_subscription<std_msgs::msg::String>(
    "rensyu", 10, std::bind(&rensyuRecive::topic_callback, this, _1));
  }

private:
  void topic_callback(const std_msgs::msg::String & msg) const
  {
    std::cout << "メッセージが受信されました: " + std::to_string(msg.data.c_str()) << std::endl;
  }
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<rensyuRecive>());
  rclcpp::shutdown();
  return 0;
}