#include <iostream>
#include <fstream>   // 处理文件输入输出
#include <string>    // 字符串处理
#include <unistd.h>  // 提供 sleep 函数
int main(){
    std::string loadPath = "/proc/loadavg";
    std::string brightpath = "/sys/class/backlight/nvidia_0/brightness";

    std::cout << "---智能亮度监控器已启动---" << std::endl;

    while(true){
        std::ifstream loadFile(loadPath);
        double loadValue = 0.0;

        if(loadFile.is_open()){
            loadFile >> loadValue;
            loadFile.close();
        }
        int targetBrightness;
         if(loadValue > 1.0){
            targetBrightness = 80;
            std::cout << "\r[状态] 系统繁忙 (负载: " << loadValue << ") -> 亮度调高至 80 " << std::flush;
        } else {
            // 否则系统比较空闲
            targetBrightness = 30;
            std::cout << "\r[状态] 系统空闲 (负载: " << loadValue << ") -> 亮度降低至 30 " << std::flush;
        }

        std::ofstream brightFile(brightpath);
        if (brightFile.is_open()) {
            brightFile << targetBrightness; // 向内核发送新的亮度值
            brightFile.close();
        } else {
            std::cerr << "\n[错误] 无法写入硬件文件，请检查是否使用了 sudo！" << std::endl;
            return 1;
        }

        // --- 第四步：休眠 5 秒 ---
        sleep(5); 
    }

    return 0;
}