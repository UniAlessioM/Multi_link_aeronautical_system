//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
//

package simulation;

//
// The element source of incoming transmission to a Ground Station
// On current model the Aircraft only send packets and never receive
simple Aircraft
{
    parameters:
        int L = default(1024); // Packet Size
        double T @unit(s) = default(10s); //Inter Packet Time
    gates:
        output transmitter; // remeber wireless!
}
