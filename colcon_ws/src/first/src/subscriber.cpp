#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

class zero : public rclcpp::Node {
public:
    zero() : Node("zero"){
        subscription_ = this->create_subscription<std_msgs::msg::Int32>(
            "count_topic", 10,
            [this](const std_msgs::msg::Int32::SharedPtr msg){
                topic_callback(msg);
            }

        );
    }

private:
    void topic_callback(const std_msgs::msg::Int32::SharedPtr msg)const {
        RCLCPP_INFO(this->get_logger(), "I heard it : '%d'", msg->data);
    }
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;

};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv );
    rclcpp::spin(std::make_shared<zero>());
    rclcpp::shutdown();
    return 0;

}
