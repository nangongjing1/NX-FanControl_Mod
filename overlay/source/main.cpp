// main.cpp
// 在包含 tesla.hpp 前定义 TESLA_INIT_IMPL 以获取实现
#define TESLA_INIT_IMPL
#include <exception_wrap.hpp>
#include <tesla.hpp>
#include "main_menu.hpp"
#include "utils.hpp"

class NxFanControlOverlay : public tsl::Overlay {
public:
    virtual void initServices() override {
        fsdevMountSdmc();
        pmshellInitialize();
        pmdmntInitialize();
        InitializeSensors();
    }

    virtual void exitServices() override {
        CloseSensors();
        pmdmntExit();
        fsdevUnmountAll();
        pmshellExit();
    }

    virtual std::unique_ptr<tsl::Gui> loadInitialGui() override {
        return initially<MainMenu>();
    }
};

int main(int argc, char **argv) {
    return tsl::loop<NxFanControlOverlay>(argc, argv);
}
