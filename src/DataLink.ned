package multi_link_aeronautical_system;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps); //Bandwidth
        volatile double distTime @unit(s);    //Service time - extracted anew every call

		@signal[queue](type=long);
		@statistic[queue](title="Queue length"; record=timeavg,max,vector; interpolationmode=sample-hold);

    gates:
        input packetIn;
        output packetToGS;
}
