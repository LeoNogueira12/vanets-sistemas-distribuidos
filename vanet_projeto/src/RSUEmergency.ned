simple RSUEmergency like org.car2x.veins.base.modules.IBaseApplLayer {
    parameters:
        @class(RSUEmergency);
        int headerLength = default(88bit) @unit(bit);
        bool sendBeacons = default(true);
        int beaconLengthBits = default(256bit) @unit(bit);
        int beaconUserPriority = default(7);
        double beaconInterval = default(1s) @unit(s);
        int dataLengthBits = default(1024bit) @unit(bit);
        bool dataOnSch = default(false);
        int dataUserPriority = default(7);
        bool avoidBeaconSynchronization = default(true);
        bool sendWSA = default(false);
        int wsaLengthBits = default(250bit) @unit(bit);
        double wsaInterval = default(1s) @unit(s);
    gates:
        input lowerLayerIn;
        output lowerLayerOut;
        input lowerControlIn;
        output lowerControlOut;
}
