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
	class WebClientLoco : public WebClientBase
	{
		public:
			WebClientLoco() = delete;
			WebClientLoco(const WebClientLoco&) = delete;
			WebClientLoco& operator=(const WebClientLoco&) = delete;

			inline WebClientLoco(Manager& manager, WebClientReply& client, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleLoco(const std::map<std::string,std::string>& arguments);
			void HandleLocoBaseSpeed(const std::map<std::string,std::string>& arguments);
			void HandleLocoBaseOrientation(const std::map<std::string,std::string>& arguments);
			void HandleLocoFunction(const std::map<std::string,std::string>& arguments);
			void HandleLocoEdit(const std::map<std::string,std::string>& arguments);
			void HandleLocoSave(const std::map<std::string,std::string>& arguments, const std::string& postFile);
			void HandleLocoList();
			void HandleLocoAskDelete(const std::map<std::string,std::string>& arguments);
			void HandleLocoDelete(const std::map<std::string,std::string>& arguments);
			void HandleLocoRelease(const std::map<std::string,std::string>& arguments);
			void HandleLocoAddTimeTable(const std::map<std::string,std::string>& arguments);
			void HandleLocoSelector(const std::map<std::string,std::string>& arguments);
			void HandleCheckLocoAddress(const std::map<std::string,std::string>& arguments);

		private:
			static std::string ReformatLocoImage(const std::string& image,
				const unsigned int width,
				const unsigned int height,
				bool& success);
	};
}} // namespace Server::Web

