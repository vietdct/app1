#pragma once
#include <atlconv.h>
#include <filesystem>
#include <format>
#include <Shlwapi.h>
#include  <iostream>

class CoreConfig
{
public:
    inline static CoreConfig& GetInstance() {
        static CoreConfig instance;
        return instance;
    }

    // Trả về đường dẫn đầy đủ đến file csv
    inline std::string GetPrinterListPath() const {
        return m_printerListPath;
    }
    
    inline std::string GetFirmwareLogPath() const
    {
        return m_firmwareLogPath;
    }

    time_t DelayTime() const
    {
        return m_delayTime;
    }

private:
    time_t m_delayTime = 30;
    
    inline CoreConfig() {
        InitPaths();
    }

    inline void InitPaths()
    {
        TCHAR szPath[MAX_PATH];
        if (GetModuleFileName(NULL, szPath, MAX_PATH)) 
        {
            // 1. Lấy thư mục chứa file .exe
            PathRemoveFileSpec(szPath);
    
            // 2. Chuyển TCHAR[] sang std::filesystem::path 
            // std::filesystem xử lý rất tốt Unicode trên Windows
            std::filesystem::path baseDir(szPath);
            std::filesystem::path dataDir = baseDir/ "../../data";
            std::cout << dataDir.string() << std::endl;
            // 3. Kiểm tra và tạo thư mục nếu chưa có
            try {
                if (!std::filesystem::exists(dataDir)) {
                    std::filesystem::create_directories(dataDir);
                }
            } catch (const std::filesystem::filesystem_error&) {
            }

            m_printerListPath = (dataDir / "printer_list.csv").string();
            m_firmwareLogPath = (dataDir / "firmware_log.txt").string();
            // Nếu bạn vẫn muốn dùng std::format để gán các đường dẫn khác:
            //std::string strBaseDir = ATL::CW2A(szPath); 
            //std::string logPath = std::format("{}\\data\\firmware_log.txt", strBaseDir);
        }
    }

    std::string m_printerListPath;
    std::string m_firmwareLogPath;
};

