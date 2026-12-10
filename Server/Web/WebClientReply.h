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

#include <string>

#include "Languages.h"
#include "Logger/Logger.h"
#include "Server/Web/HtmlTag.h"

namespace Server { namespace Web
{
	// Interface used by the web client parts to send replies to the browser.
	// The parts do not need to know the complete WebClient.
	class WebClientReply
	{
		public:
			enum ResponseType : unsigned char
			{
				ResponseInfo = 'i',
				ResponseWarning = 'w',
				ResponseError = 'e'
			};

			WebClientReply(const WebClientReply&) = delete;
			WebClientReply& operator=(const WebClientReply&) = delete;

			virtual ~WebClientReply()
			{
			}

			virtual void ReplyHtmlWithHeader(const HtmlTag& tag) = 0;

			inline void ReplyResponse(const std::string& text)
			{
				ReplyHtmlWithHeader(HtmlTag().AddContent(text));
			}

			inline void ReplyResponse(ResponseType type, const std::string& text)
			{
				std::string s(1, static_cast<unsigned char>(type));
				s.append(text);
				ReplyResponse(s);
			}

			template<typename... Args>
			inline void ReplyResponse(ResponseType type, Languages::TextSelector text, Args... args)
			{
				std::string s(1, static_cast<unsigned char>(type));
				s.append(Logger::Logger::Format(Languages::GetText(text), args...));
				ReplyResponse(s);
			}

			inline void ReplyHtmlWithHeaderAndParagraph(const std::string& content)
			{
				ReplyHtmlWithHeader(HtmlTag("p").AddContent(content));
			}

			inline void ReplyHtmlWithHeaderAndParagraph(const char* content)
			{
				ReplyHtmlWithHeaderAndParagraph(std::string(content));
			}

			template<typename... Args>
			inline void ReplyHtmlWithHeaderAndParagraph(const Languages::TextSelector text, Args... args)
			{
				ReplyHtmlWithHeaderAndParagraph(Logger::Logger::Format(Languages::GetText(text), args...));
			}

		protected:
			inline WebClientReply()
			{
			}
	};
}} // namespace Server::Web

