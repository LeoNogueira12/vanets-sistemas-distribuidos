#include "NormalApp.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"

Define_Module(NormalApp);

void NormalApp::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);
    if (stage == 0) {
        receivedEmergencyMsgs = registerSignal("receivedEmergencyMsgs");

        std::string vType = traciVehicle->getTypeId();
        if (vType == "ambulancia" || vType == "policia") {
            isEmergencyVehicle = true;
            traciVehicle->setColor(TraCIColor(255, 0, 0, 255));
            EV << "\n========================================\n"
               << "[EMERGENCIA] Veiculo " << myId << " tipo=" << vType << " ativado!\n"
               << "========================================\n";
        }

        beaconTimer = new cMessage("beaconTimer");
        scheduleAt(simTime() + uniform(0, 1), beaconTimer);
    }
}

void NormalApp::handleSelfMsg(cMessage* msg) {
    if (msg == beaconTimer) {
        if (isEmergencyVehicle) {
            sendEmergencyMessage();
        } else {
            sendBeacon();
        }
        scheduleAt(simTime() + (isEmergencyVehicle ? 0.5 : 1.0), beaconTimer);
    } else if (msg == resumeTimer) {
        resumeNormal();
    }
}

void NormalApp::sendBeacon() {
    TraCIDemo11pMessage* beacon = new TraCIDemo11pMessage();
    populateWSM(beacon);
    beacon->setName("beacon");
    beacon->setUserPriority(3);
    sendDown(beacon);
}

void NormalApp::sendEmergencyMessage() {
    TraCIDemo11pMessage* emergency = new TraCIDemo11pMessage();
    populateWSM(emergency);
    emergency->setName("emergency");
    emergency->setUserPriority(7);
    EV << "\n========================================\n"
       << "[EMERGENCIA] Veiculo " << myId << " enviando alerta! Priority=AC_VO (UP=7)\n"
       << "========================================\n";
    sendDown(emergency);
}

void NormalApp::onWSM(BaseFrame1609_4* frame) {
    TraCIDemo11pMessage* wsm = check_and_cast<TraCIDemo11pMessage*>(frame);
    if (std::string(wsm->getName()) == "emergency" && !isEmergencyVehicle) {
        emit(receivedEmergencyMsgs, 1);
        EV << "\n>>> PRIVILEGIO ATIVADO: Veiculo " << myId
           << " parou para dar passagem!\n";
        if (!emergencyActive) {
            emergencyActive = true;
            traciVehicle->setSpeed(0.0);
            traciVehicle->setColor(TraCIColor(255, 165, 0, 255));
            resumeTimer = new cMessage("resumeTimer");
            scheduleAt(simTime() + 5.0, resumeTimer);
        }
    }
}

void NormalApp::resumeNormal() {
    emergencyActive = false;
    traciVehicle->setSpeedMode(31);
    traciVehicle->setSpeed(-1);
    traciVehicle->setColor(TraCIColor(255, 255, 255, 255));
    EV << "[NormalApp] Veiculo " << myId << " retomou o movimento.\n";
}

void NormalApp::onWSA(DemoServiceAdvertisment* wsa) {}

void NormalApp::handlePositionUpdate(cObject* obj) {
    DemoBaseApplLayer::handlePositionUpdate(obj);
}

void NormalApp::finish() {
    cancelAndDelete(beaconTimer);
    if (resumeTimer && resumeTimer->isScheduled()) cancelAndDelete(resumeTimer);
    DemoBaseApplLayer::finish();
}
