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

#pragma once

#include <map>
#include <string>

#include "Logger/Logger.h"
#include "Manager.h"
#include "Server/Web/WebClientBase.h"

namespace Server { namespace Web
{
	class WebClientMultipleUnit : public WebClientBase
	{
		public:
			WebClientMultipleUnit() = delete;
			WebClientMultipleUnit(const WebClientMultipleUnit&) = delete;
			WebClientMultipleUnit& operator=(const WebClientMultipleUnit&) = delete;

			inline WebClientMultipleUnit(Manager& manager, WebClientReply& client, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleMultipleUnitEdit(const std::map<std::string,std::string>& arguments);
			void HandleMultipleUnitSave(const std::map<std::string,std::string>& arguments);
			void HandleMultipleUnitList();
			void HandleMultipleUnitAskDelete(const std::map<std::string,std::string>& arguments);
			void HandleMultipleUnitDelete(const std::map<std::string,std::string>& arguments);
			void HandleMultipleUnitRelease(const std::map<std::string,std::string>& arguments);

			std::map<std::string,ObjectID> GetMultipleUnitSlaveOptions() const;
	};
}} // namespace Server::Web

