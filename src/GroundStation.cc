#include "GroundStation.h"

Define_Module(GroundStation);

void GroundStation::initialize(){
    delaySignal = registerSignal("e2eDelay");
}

void GroundStation::handleMessage(cMessage* msg){
    Packet* incoming = check_and_cast<Packet*>(msg);
    /**
     * Since we know the size of the packet we can exploit
     * it to distinct SP and MP case without particular specialization
     * and obtain a simple e2e delay evaluation
     */

    if (Fragment* f = dynamic_cast<Fragment*>(msg)) {
        EV_INFO << "Frammento " << (f->getIndex() + 1) << " di " << getParentModule()->par("K").intValue() << endl;
    }

    // eseguito sia per Packet sia per Fragment
    auto key = make_pair(incoming->getGenTime(), incoming->getAircraftID());
    int& bit = packet_tracker[key];
    bit += incoming->getSize();

    if (bit >= par("L").intValue()) {
        simtime_t ritardo = simTime() - incoming->getGenTime();
        EV_INFO << "Pacchetto completo dall'aereo " << incoming->getAircraftID()
                << ", ritardo = " << ritardo << endl;
        emit(delaySignal, simTime() - incoming->getGenTime());
        packet_tracker.erase(key);
    }

    delete incoming;
}

