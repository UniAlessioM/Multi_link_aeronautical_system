#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

class DataLink : public cSimpleModule{

protected:
    virtual void handleMessage(cMessage* msg);
};
