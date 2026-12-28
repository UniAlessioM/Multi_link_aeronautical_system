#pragma once

#include "GroundStation.h"

namespace AircraftSimulation{

Define_Module(GroundStation);

/**
 * @todo implement
 */
GroundStation::initialize(){

}

/**
 * @todo implement
 */
GroundStation::handleMessage(cMessage* msg){
    Packet* incoming = check_and_cast<Packet*>(msg);

    /**
     * Since we know the size of the packet we can exploit
     * it to distinct SP and MP case without particular specialization
     * and obtain a simple e2e delay evaluation
     */

    // Single Path case
    if(incoming->getSize() >= getParentModule()->par("L")){
        EV_INFO << "GroundStation: received packet from " << incoming->getAircraftID() << std::endl;
        // calculate e2e delay...
    }
    // Multi Path case
    else{
        std::pair<> key = std::pair<simtime_t,unsigned>(incoming->getGenTime(),incoming->getAircraftID());
        // Already have an entry with part of message
        if(this->packet_tracker.contains(key)){
            this->packet_tracker[key] += incoming->getSize();
            if(this->packet_tracker[key] >= getParentModule()->par("L")){
                EV_INFO << "GroundStation: received packet " << key << std::endl;
                // calculate e2e delay...
                this->packet_tracker.erase(key);
            }
        }
        else{
            // Initialize entry for message
            this->packet_tracker[key] = incoming->getSize();
        }
    }
}

}
