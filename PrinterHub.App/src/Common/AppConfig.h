#pragma once

namespace PrinterHub::App
{
    class AppConfig
    {
        AppConfig() = default;
    public:
        AppConfig& GetInstance() const
        {
            static AppConfig s_instance;
            return s_instance;
        }


        static constexpr int DATA_VERSION = 3;
    };
}
