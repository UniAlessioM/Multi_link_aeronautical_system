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
    if(incoming->getSize() >= par("L").intValue()){
        e2eDelayEval(incoming);
    }
    else{
        EV_INFO << "Fragment " << (dynamic_cast<Fragment*>(incoming)->getIndex() + 1) << " of " << getParentModule()->par("K").intValue() << endl;
        auto key = make_pair(incoming->getGenTime(), incoming->getAircraftID());
        int& bit = packet_tracker[key];
        bit += incoming->getSize();

        if (bit >= par("L").intValue()){
            e2eDelayEval(incoming);
            packet_tracker.erase(key);
        }
    }

    delete incoming;
}

void GroundStation::e2eDelayEval(Packet* packet){
    simtime_t delay = simTime() - packet->getGenTime();

    if ( != packet->getServiceTime()) {
        throw cRuntimeError("Delay mismatch (aircraft %d): packet %s, accumulated %s",
                            (int)packet->getAircraftID(),
                            packet.str().c_str(),
                            packet->getServiceTime().str().c_str());
    }

    EV_INFO << "Complete packet " << packet->getAircraftID()
            << ", delay = " << delay << endl;
    emit(delaySignal, delay);
}

