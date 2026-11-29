#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/float64_multi_array.hpp"
#include "example_interfaces/msg/float64.hpp"
#include "mean_length_ros/mean_length.hpp"

class SubscriberNode : public rclcpp::Node {
public:
    SubscriberNode() : Node("subscriber_node") {
        subscription_ = this->create_subscription<example_interfaces::msg::Float64MultiArray>(
            "lengths_topic", 10, std::bind(&SubscriberNode::topic_callback, this, std::placeholders::_1));
        
        publisher_ = this->create_publisher<example_interfaces::msg::Float64>("mean_topic", 10);
    }
private:
    void topic_callback(const example_interfaces::msg::Float64MultiArray::SharedPtr msg){
        auto mean_opt = meanLength(msg->data);

        if (mean_opt.has_value()) {
            auto out_msg = example_interfaces::msg::Float64();
            out_msg.data = mean_opt.value();

            RCLCPP_INFO(this->get_logger(),"收到数组，计算得到均值：%f, 已发布 ୧〃•̀ꇴ•〃૭！", out_msg.data);
            publisher_->publish(out_msg);
        } else {
            RCLCPP_WARN(this->get_logger(),"收到空数组，不计算均值，不发布（｀Δ´）！");
        }
    }

    rclcpp::Subscription<example_interfaces::msg::Float64MultiArray>::SharedPtr subscription_;
    rclcpp::Publisher<example_interfaces::msg::Float64>::SharedPtr publisher_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SubscriberNode>());
    rclcpp::shutdown();
    return 0;
}