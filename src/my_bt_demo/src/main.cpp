#include "behaviortree_cpp/action_node.h"
#include "behaviortree_cpp/bt_factory.h"
#include <iostream>

// ==========================================
// 1. 定义第一个演员：打招呼 (SayHello)
// ==========================================
class SayHello : public BT::SyncActionNode {
public:
    SayHello(const std::string& name, const BT::NodeConfig& config)
        : BT::SyncActionNode(name, config) {}

    // 【核心修复：强迫症规定】显式声明我们不需要任何输入输出接口（返回空列表）
    static BT::PortsList providedPorts() {
        return {};
    }

    BT::NodeStatus tick() override {
        std::cout << "[智能垃圾桶]: 嗨！主人你好，章敬洋为你服务！" << std::endl;
        return BT::NodeStatus::SUCCESS;
    }
};

// ==========================================
// 2. 定义第二个演员：开垃圾桶盖 (OpenTrashLid)
// ==========================================
class OpenTrashLid : public BT::SyncActionNode {
public:
    OpenTrashLid(const std::string& name, const BT::NodeConfig& config)
        : BT::SyncActionNode(name, config) {}

    // 【核心修复：强迫症规定】显式声明我们不需要任何输入输出接口（返回空列表）
    static BT::PortsList providedPorts() {
        return {};
    }

    BT::NodeStatus tick() override {
        std::cout << "[硬件驱动]: 收到指令，正在通过 STM32 驱动舵机开启垃圾桶盖..." << std::endl;
        return BT::NodeStatus::SUCCESS;
    }
};

// ==========================================
// 3. 主函数
// ==========================================
int main() {
    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<SayHello>("SayHello");
    factory.registerNodeType<OpenTrashLid>("OpenTrashLid");

    auto tree = factory.createTreeFromFile("./my_tree.xml");

    std::cout << "========= 行为树控制中心启动 =========" << std::endl;
    tree.tickExactlyOnce();
    std::cout << "========= 任务按计划安全结束 =========" << std::endl;

    return 0;
}
