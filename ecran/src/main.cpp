#include <chrono>

#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKContainers/String/NkFormat.h"
#include "NKGui/Widgets/NkGuiWidgets.h"
#include "NKwindow/NKMain.h"
#include "MarchandRules.hpp"

class EcranMarchand final : public nkentseu::renderer::NkCanvasGuiApp {
public:
    EcranMarchand() {
        Config().title = "Le marchand ambulant";
        Config().width = 960;
        Config().height = 600;
    }

protected:
    void OnTick(nkentseu::float32 deltaTime) override {
        const auto debut = std::chrono::steady_clock::now();

        ++mImages;
        mTempsSurvol += static_cast<double>(deltaTime);

        if (mTempsSurvol >= 1.5) {
            mMarcheActif = (mMarcheActif + 1) % 3;
            mTempsSurvol = 0.0;
        }

        const auto fin = std::chrono::steady_clock::now();
        mDernierTickMs =
            std::chrono::duration<double, std::milli>(fin - debut).count();
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override {
        (void)dl;
        nkgui::NkGuiContext &ctx = Gui();
        if (nkgui::BeginPanel(ctx, "Marche ambulant (sans clic)",
                              {40.0f, 40.0f, 640.0f, 380.0f})) {
            const char *nomsMarches[3] = {
                "Marche 1 : Perissable",
                "Marche 2 : Lourde",
                "Marche 3 : Rare"
            };
            nkgui::SliderFloat(ctx, nomsMarches[mMarcheActif], mCourbePrix,
                               0.0f, 1.0f);
            nkgui::EndPanel(ctx);
        }
    }

private:
    nkentseu::uint64 mImages = 0;
    double mTempsSurvol = 0.0;
    double mDernierTickMs = 0.0;
    int mMarcheActif = 0;
    nkentseu::float32 mCourbePrix = 0.5f;
};

NKENTSEU_DEFINE_APP_DATA([]() {
    nkentseu::NkAppData d{};
    d.appName = "Le marchand ambulant";
    d.appVersion = "0.1.0";
    return d;
})

int nkmain(const nkentseu::NkEntryState &state) {
    return nkentseu::renderer::NkCanvasApp::Run<EcranMarchand>(state);
}

