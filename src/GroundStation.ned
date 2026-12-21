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
// The reference Ground Station to which Aircraft hooks to
// ?It handles the resources to allow transmission/processing?
simple GroundStation
{
    parameters:
        int K;	//Number of available Data Links ?is this really the right place?
    gates:
        input receiver[K] @directIn; //Each receiver represent a Data Link (channel resources + hw/sw queue processing transmission)

}
