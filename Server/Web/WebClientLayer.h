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
	class WebClientLayer : public WebClientBase
	{
		public:
			WebClientLayer() = delete;
			WebClientLayer(const WebClientLayer&) = delete;
			WebClientLayer& operator=(const WebClientLayer&) = delete;

			inline WebClientLayer(Manager& manager, WebClientReply& client, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleLayerEdit(const std::map<std::string,std::string>& arguments);
			void HandleLayerSave(const std::map<std::string,std::string>& arguments);
			void HandleLayerList();
			void HandleLayerAskDelete(const std::map<std::string,std::string>& arguments);
			void HandleLayerDelete(const std::map<std::string,std::string>& arguments);
			void HandleLayerSelector(const std::map<std::string,std::string>& arguments);
			void HandleLayout(const std::map<std::string,std::string>& arguments);
			void HandleNewPosition(const std::map<std::string,std::string>& arguments);
			void HandleRotate(const std::map<std::string,std::string>& arguments);

		private:
			void HandleNewPositionInternal(const std::map<std::string,std::string>& arguments, std::string& result);
	};
}} // namespace Server::Web

