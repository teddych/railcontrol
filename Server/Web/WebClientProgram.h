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
	class WebClientProgram : public WebClientBase
	{
		public:
			WebClientProgram() = delete;
			WebClientProgram(const WebClientProgram&) = delete;
			WebClientProgram& operator=(const WebClientProgram&) = delete;

			inline WebClientProgram(Manager& manager, WebClientReply& client, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleProgram();
			void HandleProgramModeSelector(const std::map<std::string,std::string>& arguments);
			void HandleProgramRead(const std::map<std::string,std::string>& arguments);
			void HandleProgramWrite(const std::map<std::string,std::string>& arguments);
			void HandleProgramReadMfx(const std::map<std::string,std::string>& arguments);
			void HandleProgramWriteMfx(const std::map<std::string,std::string>& arguments);
			void HandleCvFields(const std::map<std::string,std::string>& arguments);

		private:
			HtmlTag HtmlTagProgramModeSelector(const ControlID controlID, ProgramMode& mode) const;
			HtmlTag HtmlTagCvFields(const ControlID controlID, const ProgramMode programMode) const;
			HtmlTag HtmlTagMfxFields(const ControlID controlID) const;
			HtmlTag HtmlTagInput8BitValueWithLabel() const;
			HtmlTag HtmlTagInputBitValue(std::string name) const;
	};
}} // namespace Server::Web

