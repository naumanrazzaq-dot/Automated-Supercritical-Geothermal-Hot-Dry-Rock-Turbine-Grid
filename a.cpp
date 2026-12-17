#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class BoreholeCasingException : public exception {
private:
    string faultAlert;

public:
    BoreholeCasingException(string alert) : faultAlert(alert) {}

    const char* what() const noexcept override {
        return faultAlert.c_str();
    }
};

template <typename T>
class ThermalGradientLog {
private:
    T temperatures[3];
    int count;

public:
    ThermalGradientLog() : count(0) {}

    void logTemp(T val) {
        if (count < 3) {
            temperatures[count++] = val;
        }
    }

    T getAverageTemp() const {
        T total = 0;
        for (int i = 0; i < count; i++) {
            total += temperatures[i];
        }
        return count > 0 ? total / count : 0;
    }
};

class SeismicMonitorArray {
private:
    string arrayID;
    double magnitudeRichter;

public:
    SeismicMonitorArray(string id, double mag) : arrayID(id), magnitudeRichter(mag) {}

    void reportSeismicStatus() const {
        cout << "Monitored by Seismic Array [" << arrayID << "] (Micro-tremor: "
             << fixed << setprecision(2) << magnitudeRichter << " Mw)." << endl;
    }
};

class SupercriticalHeatExchanger {
private:
    double brineTempCelsius;

public:
    SupercriticalHeatExchanger(double temp) : brineTempCelsius(temp) {}

    void verifyFluidState() const {
        if (brineTempCelsius < 374.0) {
            throw BoreholeCasingException("SUBCRITICAL DROP: Geothermal fluid fell below 374 C supercritical point.");
        }
        cout << "Titanium heat exchanger operating with " << fixed << setprecision(1)
             << brineTempCelsius << " C supercritical fluid." << endl;
    }
};

class GeothermalWellNode {
protected:
    string wellID;
    bool valvesOpen;

public:
    static int activeWells;

    GeothermalWellNode(string id) : wellID(id), valvesOpen(true) {
        activeWells++;
    }

    virtual ~GeothermalWellNode() {
        activeWells--;
    }

    virtual void executeExtractionTelemetry() = 0;

    friend class GeothermalGridController;

    friend ostream& operator<<(ostream& out, const GeothermalWellNode& well) {
        out << "[Well Node: " << well.wellID << " | Flow: " << (well.valvesOpen ? "OPEN" : "ISOLATED") << "]";
        return out;
    }
};

int GeothermalWellNode::activeWells = 0;

class DeepInjectionModule : virtual public GeothermalWellNode {
protected:
    double injectionPressureBar;

public:
    DeepInjectionModule(string id, double pressure)
        : GeothermalWellNode(id), injectionPressureBar(pressure) {}

    void checkWellheadPressure() {
        if (injectionPressureBar > 320.0) {
            throw BoreholeCasingException("OVERPRESSURE FAULT: Wellhead injection pressure exceeded 320 bar limit.");
        }
        cout << "Injection wellhead [" << wellID << "] hydraulic pressure: " << injectionPressureBar << " bar." << endl;
    }
};

class BinaryTurbineModule : virtual public GeothermalWellNode {
protected:
    double turbineRpm;

public:
    BinaryTurbineModule(string id, double rpm)
        : GeothermalWellNode(id), turbineRpm(rpm) {}

    void verifyTurbineSpin() {
        cout << "Supercritical CO2 turbine [" << wellID << "] spinning at " << turbineRpm << " RPM." << endl;
    }
};

class EnhancedGeothermalPlant : public DeepInjectionModule, public BinaryTurbineModule {
private:
    SupercriticalHeatExchanger exchanger;
    SeismicMonitorArray* seismicNet;
    ThermalGradientLog<double> rockTempLog;
    double powerOutputMW;

public:
    EnhancedGeothermalPlant(string id, double pressureBar, double rpm, double fluidTemp, SeismicMonitorArray* seismic, double outputMW)
        : GeothermalWellNode(id),
          DeepInjectionModule(id, pressureBar),
          BinaryTurbineModule(id, rpm),
          exchanger(fluidTemp),
          seismicNet(seismic),
          powerOutputMW(outputMW) {
        rockTempLog.logTemp(fluidTemp + 12.0);
        rockTempLog.logTemp(fluidTemp + 8.5);
        rockTempLog.logTemp(fluidTemp);
    }

    ~EnhancedGeothermalPlant() {
        cout << "Well " << wellID << " blowout preventers engaged and brine loop bypassed." << endl;
    }

    double operator+(const EnhancedGeothermalPlant& other) const {
        return this->powerOutputMW + other.powerOutputMW;
    }

    void executeExtractionTelemetry() override {
        cout << "\n--- Supercritical Geothermal Plant Telemetry: " << *this << " ---" << endl;
        if (seismicNet != nullptr) {
            seismicNet->reportSeismicStatus();
        }
        exchanger.verifyFluidState();
        checkWellheadPressure();
        verifyTurbineSpin();
        cout << "Mean Reservoir Rock Temp: " << fixed << setprecision(1) << rockTempLog.getAverageTemp() << " C" << endl;
        cout << "Net Baseload Output: " << setprecision(2) << powerOutputMW << " MW" << endl;
    }
};

class GeothermalGridController {
public:
    void isolateWellhead(GeothermalWellNode& well) {
        well.valvesOpen = false;
        cout << "Grid Controller Override -> Wellhead isolation valve closed on " << well.wellID << endl;
    }
};

int main() {
    SeismicMonitorArray icelandSeismic("SEISMIC-KRAFLA-01", 1.12);

    EnhancedGeothermalPlant* wellAlpha = new EnhancedGeothermalPlant("IDDP-DEEP-01", 265.0, 3600.0, 445.0, &icelandSeismic, 68.50);
    EnhancedGeothermalPlant* wellBeta = new EnhancedGeothermalPlant("IDDP-DEEP-02", 342.5, 3550.0, 420.0, &icelandSeismic, 54.25);

    GeothermalWellNode* geoGrid[2] = { wellAlpha, wellBeta };

    for (int i = 0; i < 2; i++) {
        try {
            geoGrid[i]->executeExtractionTelemetry();
        } catch (const BoreholeCasingException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    double combinedGeoMW = *wellAlpha + *wellBeta;
    cout << "\nCombined Geothermal Grid Output: " << fixed << setprecision(2) << combinedGeoMW << " MW" << endl;

    GeothermalGridController controller;
    controller.isolateWellhead(*wellAlpha);

    cout << "\nActive Geothermal Wells: " << GeothermalWellNode::activeWells << endl;

    for (int i = 0; i < 2; i++) {
        delete geoGrid[i];
    }

    cout << "Active Wells After Isolation: " << GeothermalWellNode::activeWells << endl;

    return 0;
}
