
#pragma once

#include "veins/veins.h"
#include "veins/base/modules/BaseMacLayer.h"
#include "veins/modules/phy/PhyLayer80211p.h"
#include "veins/modules/utility/MacToPhyControlInfo11p.h"
#include "veins/modules/messages/Mac80211Pkt_m.h"
#include "veins/modules/utility/Consts80211p.h"
#include "veins/modules/mac/ieee80211p/DemoBaseApplLayerToMac1609_4Interface.h"
#include "veins/modules/phy/Decider80211p.h"

namespace veins {

class VEINS_API AlohaMac :
    public BaseMacLayer,
    public DemoBaseApplLayerToMac1609_4Interface {

protected:
    Mac80211pToPhy11pInterface* phy80211p = nullptr;

    double txPower_mW = 20;
    Channel channel = Channel::cch;
    MCS mcs = MCS::ofdm_qpsk_r_1_2;

    // Packet counters
    long sentPackets = 0;
    long receivedPackets = 0;

    // PHY reception error counters
    long collisionPackets = 0;
    long receptionWhileSending = 0;
    long bitErrorPackets = 0;

protected:
    virtual void initialize(int stage) override;
    virtual void handleUpperMsg(cMessage* msg) override;
    virtual void handleLowerMsg(cMessage* msg) override;
    virtual void handleLowerControl(cMessage* msg) override;
    virtual void finish() override;

    void sendFrame(Mac80211Pkt* frame);

public:
    AlohaMac() = default;
    virtual ~AlohaMac() = default;

    // DemoBaseApplLayerToMac1609_4Interface methods
    virtual bool isChannelSwitchingActive() override {
        return false;
    }

    virtual simtime_t getSwitchingInterval() override {
        return SIMTIME_ZERO;
    }

    virtual bool isCurrentChannelCCH() override {
        return true;
    }

    virtual void changeServiceChannel(Channel channelNumber) override {
        // ALOHA uses a fixed CCH channel.
    }

    virtual const LAddress::L2Type& getMACAddress() override {
        return myMacAddr;
    }
};

} // namespace veins
