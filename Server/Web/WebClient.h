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

#include <atomic>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <thread>

#include "Logger/Logger.h"
#include "Manager.h"
#include "Network/TcpConnection.h"
#include "Server/Web/ResponseHtml.h"
#include "Server/Web/WebClientAccessory.h"
#include "Server/Web/WebClientCluster.h"
#include "Server/Web/WebClientCommands.h"
#include "Server/Web/WebClientControl.h"
#include "Server/Web/WebClientCounter.h"
#include "Server/Web/WebClientFeedback.h"
#include "Server/Web/WebClientHtml.h"
#include "Server/Web/WebClientLayer.h"
#include "Server/Web/WebClientLoco.h"
#include "Server/Web/WebClientMultipleUnit.h"
#include "Server/Web/WebClientProgram.h"
#include "Server/Web/WebClientReply.h"
#include "Server/Web/WebClientRoute.h"
#include "Server/Web/WebClientSettings.h"
#include "Server/Web/WebClientSignal.h"
#include "Server/Web/WebClientSwitch.h"
#include "Server/Web/WebClientText.h"
#include "Server/Web/WebClientTrack.h"

namespace Server { namespace Web
{
	class WebServer;

	// WebClient handles the HTTP connection of one browser.
	// The commands (?cmd=...) are handled by the web client parts (loco, signal, track, ...).
	class WebClient : public WebClientReply
	{
		public:
			WebClient() = delete;
			WebClient(const WebClient&) = delete;
			WebClient& operator=(const WebClient&) = delete;

			inline WebClient(const unsigned int id,
				Network::TcpConnection* connection, // connection must be deleted after using!
				WebServer &webserver,
				Manager& manager)
			:	WebClientReply(),
				logger(Logger::Logger::GetLogger("WebClient # " + std::to_string(id))),
				id(id),
				connection(connection),
				run(true),
				terminated(false),
				server(webserver),
				clientThread(),
				manager(manager),
				html(manager),
				commands(),
				accessory(manager, *this, logger),
				cluster(manager, *this, logger),
				control(manager, *this, logger),
				counter(manager, *this, logger),
				feedback(manager, *this, logger),
				layer(manager, *this, logger),
				loco(manager, *this, logger),
				multipleUnit(manager, *this, logger),
				program(manager, *this, logger),
				route(manager, *this, logger),
				settings(manager, *this, webserver, logger),
				signal(manager, *this, logger),
				mySwitch(manager, *this, logger),
				text(manager, *this, logger),
				track(manager, *this, logger),
				headOnly(false)
			{
				RegisterCommands();
				clientThread = std::thread(&WebClient::Worker, this);
			}

			~WebClient();

			void Worker();

			inline void Stop()
			{
				run = false;
				// wake up the worker thread if it is waiting for data of the browser
				connection->ShutdownReceive();
			}

			inline bool IsTerminated()
			{
				return terminated;
			}

			inline void ReplyHtmlWithHeader(const HtmlTag& tag) override
			{
				connection->Send(ResponseHtml(tag));
			}

		private:
			typedef WebClientCommands::Arguments Arguments;

			void RegisterCommands();

			void WorkerImpl();

			void InterpretClientRequest(const std::deque<std::string>& lines,
				std::string& method,
				std::string& uri,
				std::string& protocol,
				std::map<std::string,std::string>& arguments,
				std::map<std::string,std::string>& headers);

			std::string GetUriWithArguments(const std::string& method,
				const std::string& uri,
				const std::map<std::string,std::string>& arguments) const;

			void ParseUrlEncodedArguments(const std::string& encodedArguments,
				std::map<std::string,std::string>& arguments);

			void ParseMultipartFormData(const std::string& body,
				const std::string& boundary,
				std::map<std::string,std::string>& arguments,
				std::string& file);

			std::string GetHeaderParameter(const std::string& headerValue,
				const std::string& parameterName);

			std::string GetHeader(const std::map<std::string,std::string>& headers,
				const std::string& key,
				const std::string& defaultValue = "");

			void DeliverFile(const std::string& virtualFile);

			void DeliverFileInternal(FILE* filePointer,
				const std::string& realFile,
				const std::string& virtualFile);

			void PrintMainHTML();

			void HandleAskShutdown();
			void HandleShutdown();
			void HandleExportDatabase();
			void HandleBooster(const std::map<std::string,std::string>& arguments);
			void HandleGlobalMute(const std::map<std::string,std::string>& arguments);
			void HandleSlaveAdd(const std::map<std::string,std::string>& arguments);
			void HandleLocoImage(const std::string& uri);
			void HandleUpdater(const std::map<std::string,std::string>& headers);

			Logger::Logger* logger;
			unsigned int id;
			Network::TcpConnection* connection;
			volatile std::atomic_bool run;
			volatile std::atomic_bool terminated;
			WebServer& server;
			std::thread clientThread;
			Manager& manager;
			const WebClientHtml html;
			WebClientCommands commands;
			WebClientAccessory accessory;
			WebClientCluster cluster;
			WebClientControl control;
			WebClientCounter counter;
			WebClientFeedback feedback;
			WebClientLayer layer;
			WebClientLoco loco;
			WebClientMultipleUnit multipleUnit;
			WebClientProgram program;
			WebClientRoute route;
			WebClientSettings settings;
			WebClientSignal signal;
			WebClientSwitch mySwitch;
			WebClientText text;
			WebClientTrack track;
			bool headOnly;
	};
}} // namespace Server::Web

