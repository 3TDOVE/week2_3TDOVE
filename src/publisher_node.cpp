#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/float64_multi_array.hpp"

using namespace std::chrono_literals;

class PublisherNode : public rclcpp::Node {
public:
    PublisherNode() : Node("publisher_node"), index_(0) {
        publisher_ = this->create_publisher<example_interfaces::msg::Float64MultiArray>("lengths_topic", 10);
        timer_ = this->create_wall_timer(1s, std::bind(&PublisherNode::timer_callback, this));
        
        data_sets_.push_back({1.1, 2.2, 3.3});
        data_sets_.push_back({}); // 空数组
        data_sets_.push_back({4.5, 5.5});
    }

private:
    void timer_callback() {
        auto message = example_interfaces::msg::Float64MultiArray();
        message.data = data_sets_[index_];
        RCLCPP_INFO(this->get_logger(), "发布第 %zu 组数据，数组大小: %zu", index_, message.data.size());
        publisher_->publish(message);
        index_ = (index_ + 1) % data_sets_.size();
    }

    rclcpp::Publisher<example_interfaces::msg::Float64MultiArray>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::vector<std::vector<double>> data_sets_;
    size_t index_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PublisherNode>());
    rclcpp::shutdown();
    return 0;
}