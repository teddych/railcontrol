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

#include <functional>
#include <map>
#include <string>

namespace Server { namespace Web
{
	// Table that maps the web command (?cmd=...) to its handler.
	// Every web client part registers its own commands.
	class WebClientCommands
	{
		public:
			typedef std::map<std::string,std::string> Arguments;
			typedef std::function<void(const Arguments&)> Handler;
			typedef std::function<void(const Arguments&, const std::string&)> HandlerWithPostFile;

			WebClientCommands(const WebClientCommands&) = delete;
			WebClientCommands& operator=(const WebClientCommands&) = delete;

			inline WebClientCommands()
			{
			}

			inline void Add(const std::string& command, const Handler& handler)
			{
				handlers[command] = [handler](const Arguments& arguments, const std::string&)
					{
						handler(arguments);
					};
			}

			inline void AddWithPostFile(const std::string& command, const HandlerWithPostFile& handler)
			{
				handlers[command] = handler;
			}

			inline bool Execute(const std::string& command,
				const Arguments& arguments,
				const std::string& postFile) const
			{
				std::map<std::string,HandlerWithPostFile>::const_iterator handler = handlers.find(command);
				if (handler == handlers.end())
				{
					return false;
				}
				handler->second(arguments, postFile);
				return true;
			}

		private:
			std::map<std::string,HandlerWithPostFile> handlers;
	};
}} // namespace Server::Web

