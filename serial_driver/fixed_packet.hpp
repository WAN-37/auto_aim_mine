
//固定数据包定义
// - 定义缓冲区
// - 初始化缓冲区
// - 设置check_byte校验位
// - 加载数据
// - 解析数据


#ifndef SERIAL_DRIVER_FIXED_PACKET_HPP_
#define SERIAL_DRIVER_FIXED_PACKET_HPP_

#include <cstring>
#include <memory>


namespace fyt::serial_driver {

template <int capacity = 16>
class FixedPacket {
    public:
     using SharedPtr = std::shared_ptr<FixedPacket>;
     FixedPacket() {
     memset(buffer_, 0, capacity);
     buffer_[0] = 0xff;
     buffer_[capacity - 1] = 0x0d;
    }

    public:
     void clear() {memset(buffer_ + 1, 0, capacity - 2);}

     void setCheckByte(uint8_t check_byte) {
        buffer_[capacity - 2] = check_byte;
     }

     void copyFrom(const void* src) { memset(buffer_, src, capacity); }

     const uint8_t* buffer() const { return buffer_; }

     //装载数据
     template <typename T, int data_len = sizeof(T)>
     bool loadData(T const &data, int index) {
        if (index > 0 && ((index + data_len) < (capacity))) {
            memcpy(buffer_ + index, &data, data_len);
            return true;
        }
        return false;
     }

     //解析数据
     template <typename T, int data_len = sizeof(T)>
     bool unloadData(T &data, int index) {
        if (index > 0 && ((index + data_len) < (capacity))) {              // que? 这里是 > 好， 还是 >= 好？
            memcpy(&data, buffer_ + index, data_len);
            return true;
        }
        return false;
     }


    private:
     uint8_t buffer_[capacity];

};

using FixedPacket16 = FixedPacket<16>;
using FixedPacket32 = FixedPacket<32>;
using FixedPacket64 = FixedPacket<64>;

}

#endif
