//基本上最根上的头文件了,基本上就是一些声明，作为最抽象接口，后面uart_transporter 里又重载了，作具体实现

#ifndef SERIAL_DRIVER_TRANSPORTER_INTERFACE_HPP_
#define SERIAL_DRIVER_TRANSPORTER_INTERFACE_HPP_

#include <memory>
#include <string>

namespace fyt::serial_driver {
class TransporterInterface {
public:
    using SharedPtr = std::shared_ptr<TransporterInterface>;
    virtual ~TransporterInterface() = default;
    virtual bool open() = 0;
    virtual void close() = 0;
    virtual bool isOpen() = 0;
   // return recv len>0, return <0 if error
    virtual int read(void *buffer, size_t len) = 0;
   // return send len>0, return <0 if error
    virtual int write(const void *buffer, size_t len) = 0;
   // get error message when open() return false.
    virtual std::string errorMessage() = 0;
};

}

#endif  // SERIAL_DRIVER_TRANSPORTER_INTERFACE_HPP_
