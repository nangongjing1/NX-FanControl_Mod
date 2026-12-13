#include "main_menu.hpp"
#include "curve_menu.hpp"
#include "settings.hpp"

MainMenu::MainMenu() {
    this->_dockedOverride = IsDockedOverride(ConfigSection);

    g_curve.loadOrDefault();
    if (this->_dockedOverride) {
        g_dockedCurve.loadOrDefault();
        this->_isDocked = IsDocked();
    }

    this->_enabled = IsRunning() != 0;

    this->_enabledBtn = new tsl::elm::ToggleListItem("应用风扇曲线", this->_enabled);
    this->_settingBtn = new tsl::elm::ListItem("设置", ">");
    this->_modeLabel = new tsl::elm::ListItem("模式: --");
    this->_socTempLabel = new tsl::elm::ListItem("核心温度: --℃");
    this->_fanSpeedLabel = new tsl::elm::ListItem("风扇转速: --%");
    this->_curveBtn = new tsl::elm::ListItem(HandheldCurveButtonLabel(), ">");
    if (this->_dockedOverride) {
        this->_dockedCurveBtn = new tsl::elm::ListItem(DockedCurveButtonLabel, ">");
    }
}

MainMenu::~MainMenu() {}

CurveStore* MainMenu::activeGraphCurve() {
    if (this->_dockedOverride && this->_isDocked) {
        return &g_dockedCurve;
    }
    return &g_curve;
}

tsl::elm::Element* MainMenu::createUI() {
    auto frame = new tsl::elm::OverlayFrame("风扇调节", std::string("南宫镜 ") + APP_VERSION);

    auto list = new tsl::elm::List();

    this->_enabledBtn->setStateChangedListener([this](bool state) {
        this->_enabled = state;
        SetEnabled(ConfigSection, state);

        if (state) {
            CreateB2F();
            if (IsRunning() == 0) {
                const NcmProgramLocation programLocation{
                    .program_id = SysFanControlID,
                    .storageID = NcmStorageId_None,
                };
                u64 pid = 0;
                pmshellLaunchProgram(0, &programLocation, &pid);
            }
        } else {
            RemoveB2F();
            if (IsRunning() != 0) {
                pmshellTerminateProgram(SysFanControlID);
            }
        }

        return true;
    });
    list->addItem(this->_enabledBtn);

    list->addItem(new tsl::elm::CategoryHeader("设置", true));
    this->_settingBtn->setClickListener([](uint64_t keys) {
        if (keys & HidNpadButton_A) {
            g_navJump.clear();
            tsl::swapTo<Settings>();
            return true;
        }
        return false;
    });
    list->addItem(this->_settingBtn);

    list->addItem(new tsl::elm::CategoryHeader("实时监控", true));
    list->addItem(this->_modeLabel);
    list->addItem(this->_socTempLabel);
    list->addItem(this->_fanSpeedLabel);

    list->addItem(new tsl::elm::CategoryHeader("风扇曲线", true));
    list->addItem(new tsl::elm::CustomDrawer([this](tsl::gfx::Renderer* r, s32 x, s32 y, s32 w, s32 h) { CurveStore* c = this->activeGraphCurve(); DrawFanCurveGraph(r, x, y, w, h, c->points, c->count, this->_liveTemp); }), FanGraphHeight);

    this->_curveBtn->setClickListener([](uint64_t keys) {
        if (keys & HidNpadButton_A) {
            g_editCurve = &g_curve;
            g_navJump.clear();
            tsl::swapTo<CurveMenu>();
            return true;
        }
        return false;
    });
    list->addItem(this->_curveBtn);

    if (this->_dockedCurveBtn != nullptr) {
        this->_dockedCurveBtn->setClickListener([](uint64_t keys) {
            if (keys & HidNpadButton_A) {
                g_editCurve = &g_dockedCurve;
                g_navJump.clear();
                tsl::swapTo<CurveMenu>();
                return true;
            }
            return false;
        });
        list->addItem(this->_dockedCurveBtn);
    }

    if (!g_navJump.empty()) {
        list->jumpToItem(g_navJump);
        g_navJump.clear();
    }

    frame->setContent(list);

    return frame;
}

void MainMenu::update() {
    static u64 counter = 0;
    counter++;

    if (counter % 6 == 0) {
        this->_isDocked = IsDocked();
        this->_modeLabel->setText(std::string("模式: ") + (this->_isDocked ? "底座" : "掌机"));

        float socTemp = GetSOCTemperature();
        this->_liveTemp = socTemp;
        if (socTemp >= 0) {
            this->_socTempLabel->setText("核心温度: " + std::to_string((int)socTemp) + "℃");
        } else {
            this->_socTempLabel->setText("核心温度: 错误");
        }

        float fanSpeed = GetFanSpeed();
        if (fanSpeed >= 0) {
            this->_fanSpeedLabel->setText("风扇转速: " + std::to_string((int)fanSpeed) + "%");
        } else {
            this->_fanSpeedLabel->setText("风扇转速: 错误");
        }
    }
}
