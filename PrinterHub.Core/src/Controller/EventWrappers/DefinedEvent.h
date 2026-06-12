#pragma once

struct CsvFileLoadSuccessEvent
{
};

struct FirmwareLogLoadSuccessEvent
{
};

struct CsvFileSaveSuccessEvent
{
};

struct PrinterLoadSuccessEvent
{
};

struct PrinterManagerHasApplyChanged
{
};

struct TicketServiceHasApplyChanged
{
};

struct FirmwareManagerHasApplyChanged
{
};

struct OnFirmwareAddedEvent
{
    inline static bool status = true;
};

struct OnTicketAddedEvent
{
};

struct PrinterChangedEvent
{
    bool result;
    std::string printerId;
    std::string message;
};

struct PrinterUpdatedEvent
{
    bool result;
    std::string message;
};

struct PrinterFilterAppliedEvent
{
    size_t count;
};

struct UnSaveChangedEvent
{
};
struct SaveAllChangedEvent
{
};

struct FirmwareQueueChangedEvent
{
    
};
