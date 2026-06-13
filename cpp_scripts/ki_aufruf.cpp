#include <iostream>
#include <string>
#include <cstdlib>
#include <array>

// Funktion: Ruft das Python-KI-Skript auf und gibt das Ergebnis zurück
bool ki_analysiere_bild(const std::string& bild_pfad) {
    
    // Python-Befehl zusammenbauen
    std::string cmd = "python predict.py \"" + bild_pfad + "\"";
    
    // Befehl ausführen und Ausgabe lesen
    std::array<char, 128> buffer;
    std::string result;
    
    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) {
        std::cerr << "Fehler: Konnte Python nicht starten!" << std::endl;
        return false;
    }
    
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }
    
    _pclose(pipe);
    
    // JSON parsen (einfach - nur für dieses Format)
    // Ergebnis sieht so aus: {"result": true} oder {"result": false}
    bool ist_korrekt = (result.find("\"result\": true") != std::string::npos);
    
    return ist_korrekt;
}

int main() {
    std::cout << "=== C++ KI-Aufruf Test ===" << std::endl;
    
    // Pfad zu deinem Testbild (muss existieren!)
    std::string bild_pfad = "test.jpg";
    
    std::cout << "Analysiere Bild: " << bild_pfad << std::endl;
    
    bool ergebnis = ki_analysiere_bild(bild_pfad);
    
    if (ergebnis) {
        std::cout << "LKW ist KORREKT positioniert!" << std::endl;
    } else {
        std::cout << "LKW ist FALSCH positioniert!" << std::endl;
    }
    
    return 0;
}