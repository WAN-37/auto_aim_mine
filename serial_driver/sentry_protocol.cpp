#include "rm_serial_driver/protocol/sentry_protocol.hpp"
#include "rm_serial_driver/protocol/sentry_protocol.hpp"

namespace fyt::driver::protocol {
ProtocolSentry::ProtocolSentry(std::string_view port_name, bool enable_data_print) {
    auto uart_transporter = std::make_shared<UartTransporter>(std::string(port_name));
    //创建packet_tool串口工具
    packet_tool_ = std::make_shared<FixedPacketTool<32>>(uart_transporter);
    packet_tool_->setEnableDataPrint(enable_data_print);
} 

void ProtocolSentry::send(const rm_interfaces::msg::GimbalCmd &data) {
    packet_.loadData<unsigned char>(data::data.file_advice);    
}

}