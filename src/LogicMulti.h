#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Fragment.h"

class LogicMulti : public cSimpleModule{

protected:
    virtual void handleMessage(cMessage* msg);
};

