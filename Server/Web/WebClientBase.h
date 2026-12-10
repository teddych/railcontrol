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

#include "Logger/Logger.h"
#include "Manager.h"
#include "Server/Web/WebClientCommands.h"
#include "Server/Web/WebClientHtml.h"
#include "Server/Web/WebClientReply.h"

namespace Server { namespace Web
{
	// Common base class of all web client parts (loco, signal, track, ...).
	class WebClientBase
	{
		public:
			WebClientBase() = delete;
			WebClientBase(const WebClientBase&) = delete;
			WebClientBase& operator=(const WebClientBase&) = delete;

			virtual ~WebClientBase()
			{
			}

			// every part registers the commands it is responsible for
			virtual void RegisterCommands(WebClientCommands& commands) = 0;

		protected:
			typedef WebClientCommands::Arguments Arguments;

			inline WebClientBase(Manager& manager,
				WebClientReply& client,
				Logger::Logger* logger)
			:	manager(manager),
				client(client),
				html(manager),
				logger(logger)
			{
			}

			Manager& manager;
			WebClientReply& client;
			const WebClientHtml html;
			Logger::Logger* logger;
	};
}} // namespace Server::Web

