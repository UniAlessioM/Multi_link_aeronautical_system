#pragma once

#include "DataLink.h"

namespace AircraftSimulation{

Define_Module(DataLink);

/**
 * @todo implement
 */
DataLink::initialize(){
    int K = this->par("K");
    receiver = new std::list<int>[K];
}

/**
 * @todo implement
 */
DataLink::handleMessage(cMessage* msg){

}

}
