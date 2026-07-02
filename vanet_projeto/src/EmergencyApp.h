#pragma once

#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"

using namespace veins;

class EmergencyApp : public DemoBaseApplLayer {
public:
    void initialize(int stage) override;
    void finish() override;

protected:
    void onWSM(BaseFrame1609_4* wsm) override;
    void onWSA(DemoServiceAdvertisment* wsa) override;
    void handleSelfMsg(cMessage* msg) override;
    void handlePositionUpdate(cObject* obj) override;

private:
    bool isEmergency = false;
    cMessage* emergencyTimer = nullptr;

    void sendEmergencyMessage();

    // Estatísticas
    simsignal_t sentEmergencyMsgs;
    simsignal_t channelAccessDelay;
};