#include <chrono>
#include <iostream>
#include <string>

int main() {
    int jour = 1;
    double capital = 100.0;
    std::string marche = "Marche central";

    for (int frame = 1; frame <= 3; ++frame) {
        auto debut = std::chrono::steady_clock::now();

        std::cout << "Frame " << frame
                  << " | Jour " << jour
                  << " | Marche: " << marche
                  << " | Capital: " << capital << "\n";

        auto fin = std::chrono::steady_clock::now();
        double frame_ms = std::chrono::duration<double, std::milli>(fin - debut).count();
        std::cout << "Temps image: " << frame_ms << " ms\n";
    }
    return 0;
}
