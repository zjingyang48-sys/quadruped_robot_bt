# Quadruped Robot Behavior Tree Brain (基于 BehaviorTree.CPP V4)

这是一个基于 **ROS2** 和 **BehaviorTree.CPP V4** 框架开发的四足机器人（机械狗）高级业务决策与安全调度大脑。系统通过行为树（Behavior Tree）实现高度解耦的宏观行为管理，具备**突发跌倒自恢复、低电量自动返航、感知级地形步态自适应**等工业级安全冗余与业务控制逻辑。

---

## 🛠️ 系统架构与设计哲学

本项目核心利用了行为树的 **层级压制（Fallback 决策金字塔）** 机制。摒弃了传统有限状态机（FSM）臃肿嵌套且难以维护的 `if-else` 逻辑，建立了以下绝对安全秩序：
$$\text{摔倒自救 (最高优先级)} \rightarrow \text{低电量返航 (次高优先级)} \rightarrow \text{自主巡逻 (基础业务层)}$$

### 核心行为树拓扑图 (XML 逻辑架构)
```xml
<root main_tree_to_execute="QuadrupedBrain" BTCPP_format="4">
    <BehaviorTree ID="QuadrupedBrain">
        <Fallback name="GlobalSafetyLogic">
            
            <Sequence name="FallRecovery">
                <Condition ID="IsRobotFallen" />
                <Action    ID="StopAllMotors" />
                <Action    ID="ExecuteRecoveryGait" />
            </Sequence>

            <Sequence name="BatteryCheck">
                <Condition ID="IsBatteryLow" />
                <Action    ID="SwitchToEnergySavingMode" />
                <Action    ID="NavigateToDockingStation" />
                <Action    ID="DockAndCharge" />
            </Sequence>

            <Sequence name="PatrolRoutine">
                <Action ID="NavigateToWaypoint" target_pose="Waypoint_A" />
                <Fallback name="GaitAdaptation">
                    <Sequence name="StairsHandling">
                        <Condition ID="IsTerrainStairs" />
                        <Action    ID="SwitchGait" target_gait="StairClimbing" />
                    </Sequence>
                    <Sequence name="RoughTerrainHandling">
                        <Condition ID="IsTerrainRough" />
                        <Action    ID="SwitchGait" target_gait="Trot" />
                    </Sequence>
                    <Action ID="SwitchGait" target_gait="NormalWalk" />
                </Fallback>
                <Action ID="PerformEnvironmentScan" />
            </Sequence>

        </Fallback>
    </BehaviorTree>
</root>
