#pragma once

#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"

using namespace veins;

class RSUEmergency : public DemoBaseApplLayer {
public:
    void initialize(int stage) override;
    void finish() override;

protected:
    void onWSM(BaseFrame1609_4* wsm) override;
    void onWSA(DemoServiceAdvertisment* wsa) override;
    void handleSelfMsg(cMessage* msg) override;
    void handlePositionUpdate(cObject* obj) override;

private:
    bool emergencyModeActive = false;
    std::string trafficLightId = "C";  // ID do semáforo no SUMO
    cMessage* restoreTimer = nullptr;

    void activateEmergencyMode(const std::string& vehicleId);
    void restoreNormalMode();
    void setGreenForEmergency();

    simsignal_t emergencyEventsHandled;
};