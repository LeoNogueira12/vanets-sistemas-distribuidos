#include "EmergencyApp.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"

Define_Module(EmergencyApp);

void EmergencyApp::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        sentEmergencyMsgs  = registerSignal("sentEmergencyMsgs");
        channelAccessDelay = registerSignal("channelAccessDelay");

        isEmergency = true;

        // Muda cor do veículo na simulação
        traciVehicle->setColor(TraCIColor(255, 0, 0, 255)); // Vermelho

        // Começa a enviar mensagens de emergência a cada 0.5 segundos
        emergencyTimer = new cMessage("emergencyTimer");
        scheduleAt(simTime() + 0.1, emergencyTimer);

        EV << "\n========================================\n[EmergencyApp] Veículo de emergência " << myId << " inicializado.\n";
    }
}

void EmergencyApp::handleSelfMsg(cMessage* msg) {
    if (msg == emergencyTimer) {
        sendEmergencyMessage();
        scheduleAt(simTime() + 0.5, emergencyTimer); // Envia a cada 500ms
    }
}

void EmergencyApp::sendEmergencyMessage() {
    TraCIDemo11pMessage* emergency = new TraCIDemo11pMessage();
    populateWSM(emergency);

    emergency->setName("emergency");
    emergency->setDemoData(std::to_string(myId).c_str());

    // ===== PRIVILÉGIO: AC_VO = Voice (prioridade máxima) =====
    // AIFSN mínimo + CWmin menor = acessa o canal antes dos outros
    emergency->setUserPriority(7); // 6-7 = AC_VO

    // Propaga em multi-hop (TTL = 3 saltos)
    emergency->setSerial(3);

    emit(sentEmergencyMsgs, 1);

    EV << "\n========================================\n[EmergencyApp] Enviando alerta de emergência. Priority=AC_VO (UP=7)\n";

    sendDown(emergency);
}

void EmergencyApp::onWSM(BaseFrame1609_4* frame) {
    // Veículo de emergência ignora mensagens de outros
    // (em cenários avançados, pode ouvir respostas da RSU)
}

void EmergencyApp::onWSA(DemoServiceAdvertisment* wsa) {}

void EmergencyApp::handlePositionUpdate(cObject* obj) {
    DemoBaseApplLayer::handlePositionUpdate(obj);

    // Velocidade máxima sempre (ignora limite se for emergência)
    if (isEmergency) {
        traciVehicle->setSpeedMode(0); // Sem restrições de velocidade
    }
}

void EmergencyApp::finish() {
    cancelAndDelete(emergencyTimer);
    DemoBaseApplLayer::finish();
}