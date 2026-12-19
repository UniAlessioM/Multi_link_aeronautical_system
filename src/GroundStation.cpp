#pragma once

#include "GroundStation.h"

namespace AircraftSimulation{

Define_Module(GroundStation);

/**
 * @todo implement
 */
GroundStation::initialize(){
    int K = this->par("K");
    receiver = new std::list<int>[K];
}

/**
 * @todo implement
 */
GroundStation::handleMessage(cMessage* msg){

}

}
