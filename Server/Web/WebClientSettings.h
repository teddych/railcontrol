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
	class WebServer;

	class WebClientSettings : public WebClientBase
	{
		public:
			WebClientSettings() = delete;
			WebClientSettings(const WebClientSettings&) = delete;
			WebClientSettings& operator=(const WebClientSettings&) = delete;

			inline WebClientSettings(Manager& manager, WebClientReply& client, WebServer& server, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger),
				server(server)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleSettingsEdit();
			void HandleSettingsSave(const std::map<std::string,std::string>& arguments);
			void HandleTimestamp(const std::map<std::string,std::string>& arguments);
			void HandleQrCode(const std::map<std::string,std::string>& arguments);

		private:
			HtmlTag HtmlTagQrCode(const std::string& url) const;

			WebServer& server;
	};
}} // namespace Server::Web

