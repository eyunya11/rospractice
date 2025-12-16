#include <iostream>
#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class rensyuSend : public rclcpp::Node
{
public:
    rensyuSend()
    : Node("rensyu_send")
    {
        publisher_ = this->create_publisher<std_msgs::msg::String>("rensyu", 10);

        timer_ = this->create_wall_timer(
            50ms, std::bind(&rensyuSend::TimerCallback, this));
    }

private:
    void TimerCallback()
    {
        std::string input;
        std::cout << "メッセージを入力してください: ";

        std::getline(std::cin, input);
        std::cout << "メッセージが送信されました" << std::endl;
        auto message = std_msgs::msg::String();
        message.data = input;
        publisher_->publish(message);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<rensyuSend>());
    rclcpp::shutdown();
    return 0;
}