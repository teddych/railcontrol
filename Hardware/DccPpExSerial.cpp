/*
RailControl - Model Railway Control Software

Copyright (c) 2017-2026 by Teddy / Dominik Mahrer - www.railcontrol.org

RailControl is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

RailControl is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with RailControl; see the file LICENCE. If not see
<http://www.gnu.org/licenses/>.
*/

#include "Hardware/DccPpExSerial.h"
#include "Utils/Utils.h"

namespace Hardware
{
	DccPpExSerial::DccPpExSerial(const HardwareParams* params)
	:	DccPpEx(params,
			"DCC-EX Serial / " + params->GetName() + " at serial port " + params->GetArg1(),
			params->GetName()),
		serialLine(logger, params->GetArg1(), B115200, 8, 'N', 1,
#ifdef __CYGWIN__
			false
#else
			true
#endif
			)
	{
		logger->Info(Languages::TextStarting, GetFullName());
		if (!serialLine.IsConnected())
		{
			SetCommunicationError();
		}
		Init();
	}

	bool DccPpExSerial::Send(const std::string& buffer)
	{
		if (!serialLine.IsConnected())
		{
			SetCommunicationError();
			return false;
		}

		bool ret = serialLine.Send(buffer) != -1;
		if (!ret)
		{
			logger->Error(Languages::TextUnableToSendDataToControl);
			if (!serialLine.IsConnected())
			{
				SetCommunicationError();
			}
		}

		return ret;
	}

	bool DccPpExSerial::Receive(std::string& buffer)
	{
		if (!serialLine.IsConnected())
		{
			// serial line is not available, the control will be restarted by the hardware handler
			SetCommunicationError();
			// avoid busy waiting of the receiver thread until it is terminated
			Utils::Utils::SleepForMilliseconds(100);
			return false;
		}
		return serialLine.Receive(buffer);
	}
} // namespace
