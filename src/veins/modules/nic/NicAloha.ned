
package org.car2x.veins.modules.nic;

import org.car2x.veins.modules.phy.PhyLayer80211p;
import org.car2x.veins.modules.mac.ieee80211p.AlohaMac;

module NicAloha like INic80211p
{
    parameters:
        string connectionManagerName = default("connectionManager");
        @display("i=block/ifcard");

    gates:
        input upperLayerIn;
        output upperLayerOut;
        output upperControlOut;
        input upperControlIn;
        input radioIn;

    submodules:
        phy80211p: PhyLayer80211p {
            @display("p=100,100");
        }

        alohaMac: AlohaMac {
            @display("p=100,200");
        }

    connections:
        radioIn --> phy80211p.radioIn;

        alohaMac.lowerControlOut --> phy80211p.upperControlIn;
        alohaMac.lowerLayerOut --> phy80211p.upperLayerIn;

        phy80211p.upperLayerOut --> alohaMac.lowerLayerIn;
        phy80211p.upperControlOut --> alohaMac.lowerControlIn;

        upperLayerIn --> alohaMac.upperLayerIn;
        alohaMac.upperLayerOut --> upperLayerOut;

        upperControlIn --> alohaMac.upperControlIn;
        alohaMac.upperControlOut --> upperControlOut;
}
