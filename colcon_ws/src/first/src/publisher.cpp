#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"
#include <chrono>
 
using namespace std::chrono_literals;

class zero : public rclcpp::Node{
    public:
    zero() : Node("one"), count_(0){
        publisher_ = this->create_publisher<std_msgs::msg::Int32>("count_topic", 10);
        timer_ = this->create_wall_timer(1000ms, [this]() {timer_callback();});
    }


private:
void timer_callback(){
    auto message = std_msgs::msg::Int32();
    message.data = count_++;
    RCLCPP_INFO(this->get_logger(), "announce: '%d'", message.data);
    publisher_->publish(message);

}

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    int  count_;
};

int main(int agrc ,char * agrv[]){
    rclcpp::init(agrc, agrv);
    rclcpp::spin(std::make_shared<zero>());
    rclcpp::shutdown();
    return 0;

}