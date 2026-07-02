#pragma once
#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
using namespace veins;

class NormalApp : public DemoBaseApplLayer {
public:
    void initialize(int stage) override;
    void finish() override;
protected:
    void onWSM(BaseFrame1609_4* wsm) override;
    void onWSA(DemoServiceAdvertisment* wsa) override;
    void handleSelfMsg(cMessage* msg) override;
    void handlePositionUpdate(cObject* obj) override;
private:
    bool isEmergencyVehicle = false;
    bool emergencyActive = false;
    cMessage* beaconTimer = nullptr;
    cMessage* resumeTimer = nullptr;
    void sendBeacon();
    void sendEmergencyMessage();
    void resumeNormal();
    simsignal_t receivedEmergencyMsgs;
};
