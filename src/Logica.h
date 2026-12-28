#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

namespace LogicaSimulation{

class Logica : public cSimpleModule{

protected:

    virtual void initialize();
    virtual void handleMessage(cMessage* msg);

};

}
