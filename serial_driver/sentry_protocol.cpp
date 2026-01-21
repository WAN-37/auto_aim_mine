#include "rm_serial_driver/protocol/sentry_protocol.hpp"
#include "protocol.hpp"
#include "rm_serial_driver/protocol/sentry_protocol.hpp"

namespace fyt::driver::protocol {
ProtocolSentry::ProtocolSentry(std::string_view port_name, bool enable_data_print) {
    auto uart_transporter = std::make_shared<UartTransporter>(std::string(port_name));
    //创建packet_tool串口工具
    packet_tool_ = std::make_shared<FixedPacketTool<32>>(uart_transporter);
    packet_tool_->setEnableDataPrint(enable_data_print);
} 

//云台控制信息发送
void ProtocolSentry::send(const rm_interfaces::msg::GimbalCmd &data) {
    //开火信号
    packet_.loadData<unsigned char>(data.file_advice ? FireState::Fire : FireState::NoFire, 1);
    // is_spin
    // packet_.loadData<unsigned char>(0x00, 2);
    // gimbal control
    packet_.loadData<float>(static_cast<float>(data.pitch), 4);
    packet_.loadData<float>(static_cast<float>(data.yaw), 8);
    packet_.loadData<float>(static_cast<float>(data.distance), 12);
    // // chassis control
    // // linear x
    // packet_.loadData<float>(0, 16);
    // // linear y
    // packet_.loadData<float>(0, 20);
    // // angular z
    // packet_.loadData<float>(0, 24);
    // // useless data
    // packet_.loadData<float>(0, 28);

    packet_tool_->sendPacket(packet_);   //还没看具体实现，等会儿看看，que,?
}

//底盘控制信息发送
void ProtocolSentry::send(const rm_interfaces::msg::ChassisCmd &data) {
  // packet_.loadData<unsigned char>(0x00, 1);
  // is_spin
  packet_.loadData<unsigned char>(data.is_spining ? 0x01 : 0x00, 2);
  packet_.loadData<unsigned char>(data.is_navigating ? 0x01 : 0x00, 3);
  // gimbal control
  // packet_.loadData<float>(0, 4);
  // packet_.loadData<float>(0, 8);
  // packet_.loadData<float>(0, 12);
  // chassis control
  // linear x
  packet_.loadData<float>(data.twist.linear.x, 16);
  // linear y
  packet_.loadData<float>(data.twist.linear.y, 20);
  // angular z
  packet_.loadData<float>(data.twist.angular.z, 24);
  // useless data
  // packet_.loadData<float>(0, 28);
  packet_tool_->sendPacket(packet_);
}

bool ProtocolSentry::receive(rm_interfaces::msg::SerialReceiveData &data) {
    FixedPacket<32> packet;
    if (packet_tool_->recvPacket(packet)) {
        
    }
    
     
}


}