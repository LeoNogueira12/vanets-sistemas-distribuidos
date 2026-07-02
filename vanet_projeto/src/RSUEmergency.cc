#include "RSUEmergency.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"

Define_Module(RSUEmergency);

void RSUEmergency::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        emergencyEventsHandled = registerSignal("emergencyEventsHandled");
        EV << "[RSU] Road Side Unit inicializada na interseção.\n";
    }
}

void RSUEmergency::onWSM(BaseFrame1609_4* frame) {
    TraCIDemo11pMessage* wsm = check_and_cast<TraCIDemo11pMessage*>(frame);

    if (std::string(wsm->getName()) == "emergency") {
        EV << "[RSU] Alerta de emergência recebido de " << wsm->getDemoData() << "\n";

        if (!emergencyModeActive) {
            activateEmergencyMode(std::string(wsm->getDemoData()));
        }
    }
}

void RSUEmergency::activateEmergencyMode(const std::string& vehicleId) {
    emergencyModeActive = true;
    emit(emergencyEventsHandled, 1);

    EV << "\n====== RSU: MODO EMERGÊNCIA ATIVADO para " << vehicleId << "\n";

    // Força semáforo verde na direção da ambulância
    setGreenForEmergency();

    // Restaura semáforo normal em 15 segundos
    restoreTimer = new cMessage("restoreTimer");
    scheduleAt(simTime() + 15.0, restoreTimer);
}

void RSUEmergency::setGreenForEmergency() {
    // CORRIGIDO: Usa o ponteiro do TraCI para semáforos, não do veículo
    traci->trafficlight(trafficLightId).setState("GGrr");

    EV << "[RSU] Semáforo " << trafficLightId
       << " configurado para VERDE (corredor de emergência).\n";
}

void RSUEmergency::restoreNormalMode() {
    emergencyModeActive = false;

    // CORRIGIDO: Usa o ponteiro do TraCI para semáforos
    traci->trafficlight(trafficLightId).setState("rrGG");

    EV << "[RSU] Modo normal restaurado.\n";
}

void RSUEmergency::handleSelfMsg(cMessage* msg) {
    if (msg == restoreTimer) {
        restoreNormalMode();
        delete restoreTimer;
        restoreTimer = nullptr;
    }
}

void RSUEmergency::onWSA(DemoServiceAdvertisment* wsa) {}
void RSUEmergency::handlePositionUpdate(cObject* obj) {}

void RSUEmergency::finish() {
    if (restoreTimer && restoreTimer->isScheduled()) {
        cancelAndDelete(restoreTimer);
    }
    DemoBaseApplLayer::finish();
}