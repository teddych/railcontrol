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

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>		//memset
#include <ctime>
#include <fstream>
#include <netinet/in.h>
#include <signal.h>
#include <sstream>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

#include "DataModel/DataModel.h"
#include "DataModel/AccessoryConfig.h"
#include "DataModel/LocoConfig.h"
#include "DataModel/ObjectIdentifier.h"
#include "Hardware/HardwareHandler.h"
#include "RailControl.h"
#include "Server/Web/HtmlTagAccessory.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonCommand.h"
#include "Server/Web/HtmlTagButtonCommandFullScreen.h"
#include "Server/Web/HtmlTagButtonCommandPressRelease.h"
#include "Server/Web/HtmlTagButtonCommandToggle.h"
#include "Server/Web/HtmlTagButtonCommandWide.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopup.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagCounter.h"
#include "Server/Web/HtmlTagFeedback.h"
#include "Server/Web/HtmlTagImage.h"
#include "Server/Web/HtmlTagInputCheckbox.h"
#include "Server/Web/HtmlTagInputCheckboxWithLabel.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputImageWithLabel.h"
#include "Server/Web/HtmlTagInputIntegerWithLabel.h"
#include "Server/Web/HtmlTagInputSliderLocoSpeed.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/HtmlTagRoute.h"
#include "Server/Web/HtmlTagSelectOrientation.h"
#include "Server/Web/HtmlTagSelectWithLabel.h"
#include "Server/Web/HtmlTagSignal.h"
#include "Server/Web/HtmlTagSwitch.h"
#include "Server/Web/HtmlTagText.h"
#include "Server/Web/HtmlTagTrack.h"
#include "Server/Web/ResponseCsv.h"
#include "Server/Web/ResponseHtml.h"
#include "Server/Web/ResponseHtmlFull.h"
#include "Server/Web/ResponseHtmlNotFound.h"
#include "Server/Web/ResponseHtmlNotImplemented.h"
#include "Server/Web/WebClient.h"
#include "Server/Web/WebClientStatic.h"
#include "Server/Web/WebServer.h"
#include "Utils/Integer.h"
#include "Utils/Utils.h"
#include "Version.h"

using namespace DataModel;
using LayoutPosition = DataModel::LayoutItem::LayoutPosition;
using LayoutItemSize = DataModel::LayoutItem::LayoutItemSize;
using LayoutRotation = DataModel::LayoutItem::LayoutRotation;
using Visible = DataModel::LayoutItem::Visible;
using std::deque;
using std::map;
using std::string;
using std::thread;
using std::to_string;
using std::vector;

namespace Server { namespace Web
{
	WebClient::~WebClient()
	{
		run = false;
		clientThread.join();
		delete connection;
	}

	// worker is the thread that handles client requests
	void WebClient::Worker()
	{
		Utils::Utils::SetThreadName("WebClient");
		logger->Debug(Languages::TextTcpConnectionEstablished, connection->AddressAsString());
		WorkerImpl();
		logger->Debug(Languages::TextTcpConnectionClosed, connection->AddressAsString());
		terminated = true;
	}

	void WebClient::WorkerImpl()
	{
		bool keepalive = true;

		while (run && keepalive)
		{
			const size_t ReceiveBufferSize = 8192;
			char buffer[ReceiveBufferSize];

			string request;
			while (request.find("\r\n\r\n") == string::npos && run)
			{
				int ret = connection->Receive(buffer, ReceiveBufferSize, 0);
				if (ret == -1)
				{
					if (errno != ETIMEDOUT)
					{
						logger->Debug(Languages::TextErrorReadingData, strerror(errno));
						return;
					}
					if (!run)
					{
						return;
					}
					continue;
				}
				if (ret == 0)
				{
					return;
				}
				request.append(buffer, ret);
			}

			size_t headerEnd = request.find("\r\n\r\n");
			size_t bodyStart = headerEnd + 4;
			if (headerEnd == string::npos)
			{
				return;
			}

			string header = request.substr(0, headerEnd);
			string body = request.substr(bodyStart);

			deque<string> lines;
			Utils::Utils::SplitString(header, string("\r\n"), lines);

			if (lines.size() <= 1)
			{
				return;
			}

			string method;
			string uri;
			string protocol;
			map<string, string> arguments;
			map<string, string> headers;
			InterpretClientRequest(lines, method, uri, protocol, arguments, headers);
			const int contentLengthHeader = Utils::Integer::StringToInteger(GetHeader(headers, "Content-Length", "0"), 0);
			const size_t contentLength = contentLengthHeader > 0 ? static_cast<size_t>(contentLengthHeader) : 0;
			while (body.length() < contentLength && run)
			{
				int ret = connection->Receive(buffer, std::min(ReceiveBufferSize, contentLength - body.length()), 0);
				if (ret == -1)
				{
					if (errno != ETIMEDOUT)
					{
						logger->Debug(Languages::TextErrorReadingData, strerror(errno));
						return;
					}
					if (!run)
					{
						return;
					}
					continue;
				}
				if (ret == 0)
				{
					return;
				}
				body.append(buffer, ret);
			}
			if (body.length() > contentLength)
			{
				body.resize(contentLength);
			}
			string postFile;
			if (method.compare("POST") == 0)
			{
				const string contentType = GetHeader(headers, "Content-Type");
				const string contentTypeLower = Utils::Utils::StringToLower(contentType);
				if (contentTypeLower.find("multipart/form-data") == 0)
				{
					ParseMultipartFormData(body, GetHeaderParameter(contentType, "boundary"), arguments, postFile);
				}
				else
				{
					ParseUrlEncodedArguments(body, arguments);
				}
			}
			keepalive = (GetHeader(headers, "Connection", "close").compare("keep-alive") == 0);
			logger->Info(Languages::TextHttpRequest, method, GetUriWithArguments(method, uri, arguments));
			if (!postFile.empty())
			{
				logger->Debug(Languages::TextUploadedFileContent);
				logger->HexIn(postFile);
			}

			// if method is not implemented
			if ((method.compare("GET") != 0) && (method.compare("HEAD") != 0) && (method.compare("POST") != 0))
			{
				logger->Info(Languages::TextMethodNotImplemented, id, method);
				ResponseHtmlNotImplemented response(method);
				connection->Send(response);
				return;
			}

			const string cmd = Utils::Utils::GetStringMapEntry(arguments, "cmd");
			const string locoImagePrefix = "/images/locos/";

			// handle requests
			if ((uri.compare("/") == 0) && cmd.empty())
			{
				PrintMainHTML();
			}
			else if (cmd.compare("updater") == 0)
			{
				HandleUpdater(headers);
			}
			else if ((!cmd.empty()) && commands.Execute(cmd, arguments, postFile))
			{
				// command has been handled by one of the web client parts
			}
			else if (uri.compare(0, locoImagePrefix.length(), locoImagePrefix) == 0)
			{
				HandleLocoImage(uri);
			}
			else
			{
				DeliverFile(uri);
			}
		}
	}

	void WebClient::InterpretClientRequest(const deque<string>& lines, string& method, string& uri, string& protocol, map<string,string>& arguments, map<string,string>& headers)
	{
		if (lines.size() == 0)
		{
			return;
		}

		for (auto& line : lines)
		{
			deque<string> list;
			if (line.find("HTTP/1.") == string::npos)
			{
				Utils::Utils::SplitString(line, string(": "), list);
				if (list.size() == 2)
				{
					headers[list[0]] = list[1];
				}
				continue;
			}

			Utils::Utils::SplitString(line, string(" "), list);
			if (list.size() != 3)
			{
				continue;
			}

			method = list[0];
			// transform method to uppercase
			std::transform(method.begin(), method.end(), method.begin(), ::toupper);

			// if method == HEAD set membervariable
			headOnly = method.compare("HEAD") == 0;

			// set uri and protocol
			uri = list[1];
			protocol = list[2];

			// read GET-arguments from uri
			deque<string> uriParts;
			Utils::Utils::SplitString(uri, "?", uriParts);
			if (uriParts.size() != 2)
			{
				continue;
			}

			ParseUrlEncodedArguments(uriParts[1], arguments);
		}
	}

	string WebClient::GetUriWithArguments(const string& method,
		const string& uri,
		const map<string,string>& arguments) const
	{
		if (method.compare("POST") != 0 || arguments.empty())
		{
			return uri;
		}

		const size_t queryStart = uri.find("?");
		const string baseUri = queryStart == string::npos ? uri : uri.substr(0, queryStart);
		string fullUri = baseUri + "?";
		bool firstArgument = true;
		for (auto& argument : arguments)
		{
			if (!firstArgument)
			{
				fullUri += "&";
			}
			fullUri += Utils::Utils::UrlEncode(argument.first) + "=" + Utils::Utils::UrlEncode(argument.second);
			firstArgument = false;
		}
		return fullUri;
	}

	void WebClient::ParseUrlEncodedArguments(const string& encodedArguments,
		map<string,string>& arguments)
	{
		deque<string> argumentStrings;
		Utils::Utils::SplitString(encodedArguments, "&", argumentStrings);
		for (auto& argument : argumentStrings)
		{
			if (argument.length() == 0)
			{
				continue;
			}
			string key;
			string value;
			Utils::Utils::SplitString(argument, "=", key, value);
			Utils::Utils::ReplaceString(key, "+", " ");
			Utils::Utils::ReplaceString(value, "+", " ");
			arguments[Utils::Utils::UrlDecode(key)] = Utils::Utils::UrlDecode(value);
		}
	}

	void WebClient::ParseMultipartFormData(const string& body,
		const string& boundary,
		map<string,string>& arguments,
		string& file)
	{
		if (boundary.empty())
		{
			return;
		}

		const string delimiter = "--" + boundary;
		bool fileStored = false;
		size_t delimiterStart = body.find(delimiter);
		while (delimiterStart != string::npos)
		{
			size_t partStart = delimiterStart + delimiter.length();
			if (body.compare(partStart, 2, "--") == 0)
			{
				return;
			}
			if (body.compare(partStart, 2, "\r\n") != 0)
			{
				return;
			}
			partStart += 2;

			const size_t headerEnd = body.find("\r\n\r\n", partStart);
			if (headerEnd == string::npos)
			{
				return;
			}

			map<string,string> partHeaders;
			deque<string> headerLines;
			Utils::Utils::SplitString(body.substr(partStart, headerEnd - partStart), "\r\n", headerLines);
			for (auto& headerLine : headerLines)
			{
				string key;
				string value;
				Utils::Utils::SplitString(headerLine, ": ", key, value);
				if (!key.empty())
				{
					partHeaders[key] = value;
				}
			}

			const size_t dataStart = headerEnd + 4;
			const size_t nextDelimiter = body.find("\r\n" + delimiter, dataStart);
			if (nextDelimiter == string::npos)
			{
				return;
			}

			const string contentDisposition = GetHeader(partHeaders, "Content-Disposition");
			const string name = GetHeaderParameter(contentDisposition, "name");
			const string filename = GetHeaderParameter(contentDisposition, "filename");
			if (!name.empty())
			{
				const string data = body.substr(dataStart, nextDelimiter - dataStart);
				if (filename.empty())
				{
					arguments[name] = data;
				}
				else if (!fileStored)
				{
					file = data;
					fileStored = true;
				}
			}

			delimiterStart = nextDelimiter + 2;
		}
	}

	string WebClient::GetHeaderParameter(const string& headerValue,
		const string& parameterName)
	{
		deque<string> parts;
		Utils::Utils::SplitString(headerValue, ";", parts);
		const string parameterNameLower = Utils::Utils::StringToLower(parameterName);
		for (auto& part : parts)
		{
			const size_t equalsPos = part.find("=");
			if (equalsPos == string::npos)
			{
				continue;
			}
			string key = part.substr(0, equalsPos);
			string value = part.substr(equalsPos + 1);
			const size_t keyStart = key.find_first_not_of(" \t");
			const size_t keyEnd = key.find_last_not_of(" \t");
			if (keyStart == string::npos)
			{
				continue;
			}
			key = key.substr(keyStart, keyEnd - keyStart + 1);
			if (Utils::Utils::StringToLower(key).compare(parameterNameLower) != 0)
			{
				continue;
			}

			const size_t valueStart = value.find_first_not_of(" \t");
			const size_t valueEnd = value.find_last_not_of(" \t");
			if (valueStart == string::npos)
			{
				return "";
			}
			value = value.substr(valueStart, valueEnd - valueStart + 1);
			if (value.length() >= 2 && value.front() == '"' && value.back() == '"')
			{
				value = value.substr(1, value.length() - 2);
			}
			return value;
		}
		return "";
	}

	string WebClient::GetHeader(const map<string,string>& headers,
		const string& key,
		const string& defaultValue)
	{
		for (auto& header : headers)
		{
			if (Utils::Utils::StringToLower(header.first).compare(Utils::Utils::StringToLower(key)) == 0)
			{
				return header.second;
			}
		}
		return defaultValue;
	}

	void WebClient::DeliverFile(const string& virtualFile)
	{
		string realFile;
		FILE* filePointer = nullptr;
#ifdef HTML_DATA_PATH
		realFile = string(HTML_DATA_PATH) + virtualFile;
		filePointer = fopen(realFile.c_str(), "r");
		if (!filePointer)
#endif
		{
			char workingDir[128];
			if (getcwd(workingDir, sizeof(workingDir)))
			{
				realFile = string(workingDir) + "/html" + virtualFile;
				filePointer = fopen(realFile.c_str(), "r");
			}
		}
		if (!filePointer)
		{
			ResponseHtmlNotFound response(virtualFile);
			connection->Send(response);
			logger->Info(Languages::TextFileNotFound, virtualFile);
			return;
		}

		DeliverFileInternal(filePointer, realFile.c_str(), virtualFile);
		fclose(filePointer);
	}

	void WebClient::DeliverFileInternal(FILE* filePointer,
		const string& realFile,
		const string& virtualFile)
	{
		struct stat s;
		int rc = stat(realFile.c_str(), &s);
		if (rc != 0)
		{
			return;
		}

		size_t length = virtualFile.length();
		const char* contentType = nullptr;
		if (length > 4 && virtualFile[length - 4] == '.')
		{
			if (virtualFile[length - 3] == 'i' && virtualFile[length - 2] == 'c' && virtualFile[length - 1] == 'o')
			{
				contentType = "image/x-icon";
			}
			else if (virtualFile[length - 3] == 'c' && virtualFile[length - 2] == 's' && virtualFile[length - 1] == 's')
			{
				contentType = "text/css";
			}
			else if (virtualFile[length - 3] == 'p' && virtualFile[length - 2] == 'n' && virtualFile[length - 1] == 'g')
			{
				contentType = "image/png";
			}
			else if (virtualFile[length - 3] == 't' && virtualFile[length - 2] == 't' && virtualFile[length - 1] == 'f')
			{
				contentType = "application/x-font-ttf";
			}
		}
		else if (length > 3 && virtualFile[length - 3] == '.' && virtualFile[length - 2] == 'j' && virtualFile[length - 1] == 's')
		{
			contentType = "application/javascript";
		}

		Response response;
		response.AddHeader("Cache-Control", "no-cache, must-revalidate");
		response.AddHeader("Pragma", "no-cache");
		response.AddHeader("Expires", "Sun, 12 Feb 2016 00:00:00 GMT");
		response.AddHeader("Content-Length", to_string(s.st_size));
		if (contentType != nullptr)
		{
			response.AddHeader("Content-Type", contentType);
		}
		connection->Send(response);

		if (headOnly == true)
		{
			return;
		}

		char* buffer = static_cast<char*>(malloc(s.st_size));
		if (buffer == nullptr)
		{
			return;
		}

		size_t r = fread(buffer, 1, s.st_size, filePointer);
		connection->Send(buffer, r, 0);
		free(buffer);
	}

	void WebClient::HandleAskShutdown()
	{
		HtmlTag content;
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextShutdown));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToShutdown));
		content.AddContent(HtmlTag("form").AddId("editform").AddContent(HtmlTagInputHidden("cmd", "shutdown")));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		ReplyHtmlWithHeader(content);
	}

	void WebClient::RegisterCommands()
	{
		commands.Add("askshutdown", [this](const Arguments&) { HandleAskShutdown(); });
		commands.Add("shutdown", [this](const Arguments&) { HandleShutdown(); });
		commands.Add("exportdatabase", [this](const Arguments&) { HandleExportDatabase(); });
		commands.Add("booster", [this](const Arguments& arguments) { HandleBooster(arguments); });
		commands.Add("globalmute", [this](const Arguments& arguments) { HandleGlobalMute(arguments); });
		commands.Add("stopallimmediately", [this](const Arguments&) { manager.LocoBaseStopAllImmediately(ControlTypeWebServer); });
		commands.Add("startall", [this](const Arguments&) { manager.LocoBaseStartAll(); });
		commands.Add("stopall", [this](const Arguments&) { manager.LocoBaseStopAll(); });
		commands.Add("slaveadd", [this](const Arguments& arguments) { HandleSlaveAdd(arguments); });
		commands.Add("getlocolist", [this](const Arguments&) { connection->Send(ResponseCsv(manager.GetLocoList())); });
		commands.Add("getroutelist", [this](const Arguments&) { connection->Send(ResponseCsv(manager.GetRouteList())); });

		accessory.RegisterCommands(commands);
		cluster.RegisterCommands(commands);
		control.RegisterCommands(commands);
		counter.RegisterCommands(commands);
		feedback.RegisterCommands(commands);
		layer.RegisterCommands(commands);
		loco.RegisterCommands(commands);
		multipleUnit.RegisterCommands(commands);
		program.RegisterCommands(commands);
		route.RegisterCommands(commands);
		settings.RegisterCommands(commands);
		signal.RegisterCommands(commands);
		mySwitch.RegisterCommands(commands);
		text.RegisterCommands(commands);
		track.RegisterCommands(commands);
	}

	void WebClient::HandleShutdown()
	{
		ReplyResponse(ResponseInfo, Languages::TextShutdownRailControl);
		shutdownRailControlWebserver();
	}

	void WebClient::HandleExportDatabase()
	{
		string dump;
		string result;
		const bool exported = manager.ExportDatabase(dump, result);
		if (!exported)
		{
			HtmlTag body("body");
			body.AddChildTag(HtmlTag("h1").AddContent(Languages::TextExportDatabase));
			body.AddChildTag(HtmlTag("p").AddContent(result));
			body.AddChildTag(HtmlTag("p").AddChildTag(HtmlTag("a").AddAttribute("href", "/").AddContent("RailControl")));
			connection->Send(ResponseHtmlFull(Languages::GetText(Languages::TextExportDatabase), body));
			return;
		}

		Response response;
		response.AddHeader("Cache-Control", "no-cache, must-revalidate");
		response.AddHeader("Pragma", "no-cache");
		response.AddHeader("Expires", "Sun, 12 Feb 2016 00:00:00 GMT");
		response.AddHeader("Content-Type", "application/sql; charset=utf-8");
		response.AddHeader("Content-Disposition", "attachment; filename=\"railcontrol." + to_string(std::time(nullptr)) + ".sql\"");
		response.AddHeader("Content-Length", to_string(dump.size()));
		connection->Send(response);

		if (headOnly)
		{
			return;
		}
		connection->Send(dump);
	}

	void WebClient::HandleBooster(const map<string, string>& arguments)
	{
		const bool on = Utils::Utils::GetBoolMapEntry(arguments, "on");
		if (on)
		{
			ReplyHtmlWithHeaderAndParagraph(Languages::TextTurningBoosterOn);
			manager.Booster(ControlTypeWebServer, BoosterStateGo);
		}
		else
		{
			ReplyHtmlWithHeaderAndParagraph(Languages::TextTurningBoosterOff);
			manager.Booster(ControlTypeWebServer, BoosterStateStop);
		}
	}

	void WebClient::HandleGlobalMute(const map<string, string>& arguments)
	{
		bool on = !manager.GlobalMute();
		if (arguments.count("on") > 0)
		{
			on = Utils::Utils::GetBoolMapEntry(arguments, "on");
		}
		manager.GlobalMute(ControlTypeWebServer, on);
		ReplyHtmlWithHeaderAndParagraph(Languages::TextLocoFunctionIconNoSound);
	}

	void WebClient::HandleSlaveAdd(const map<string, string>& arguments)
	{
		const string priorityString = Utils::Utils::GetStringMapEntry(arguments, "priority", "1");
		const Priority priority = Utils::Integer::StringToInteger(priorityString, 1);
		const string prefix = Utils::Utils::GetStringMapEntry(arguments, "prefix");
		HtmlTag container;
		map<string,ObjectID> options;
		if (prefix.compare("track") == 0)
		{
			options = cluster.GetTrackOptions();
		}
		else if (prefix.compare("feedback") == 0)
		{
			options = track.GetFeedbackOptions();
		}
		else if (prefix.compare("signal") == 0)
		{
			options = track.GetSignalOptions();
		}
		else if (prefix.compare("slave") == 0)
		{
			options = multipleUnit.GetMultipleUnitSlaveOptions();
		}
		container.AddChildTag(WebClientStatic::HtmlTagSlaveEntry(prefix, priorityString, ObjectNone, options));
		container.AddChildTag(HtmlTag("div").AddId(prefix + "_new_" + to_string(priority + 1)));
		ReplyHtmlWithHeader(container);
	}
	void WebClient::HandleLocoImage(const string& uri)
	{
		const string prefix = "/images/locos/";
		const size_t idStart = prefix.length();
		const size_t idEnd = uri.find('/', idStart);
		const string id = idEnd == string::npos ? uri.substr(idStart) : uri.substr(idStart, idEnd - idStart);
		const LocoID locoID = Utils::Integer::StringToInteger(id, LocoNone);
		const string image = manager.GetLocoImage(locoID);
		if (image.empty())
		{
			ResponseHtmlNotFound response(uri);
			connection->Send(response);
			return;
		}

		Response response;
		response.AddHeader("Cache-Control", "no-cache, must-revalidate");
		response.AddHeader("Pragma", "no-cache");
		response.AddHeader("Expires", "Sun, 12 Feb 2016 00:00:00 GMT");
		response.AddHeader("Content-Length", to_string(image.size()));
		response.AddHeader("Content-Type", "image/png");
		connection->Send(response);

		if (headOnly)
		{
			return;
		}
		connection->Send(image);
	}

	void WebClient::HandleUpdater(const map<string, string>& headers)
	{
		Response response;
		response.AddHeader("Cache-Control", "no-cache, must-revalidate");
		response.AddHeader("Pragma", "no-cache");
		response.AddHeader("Expires", "Sun, 12 Feb 2016 00:00:00 GMT");
		response.AddHeader("Content-Type", "text/event-stream; charset=utf-8");
		int ret = connection->Send(response);
		if (ret <= 0)
		{
			return;
		}

		unsigned int updateID = Utils::Utils::GetIntegerMapEntry(headers, "Last-Event-ID", 0);
		// new connection (not a reconnect): send update error only to this client,
		// delayed so that the client has finished loading the page
		bool sendUpdateError = false;
		if (updateID == 0)
		{
			updateID = 1;
			sendUpdateError = server.UpdateAvailable();
		}
		const std::chrono::steady_clock::time_point updateErrorTime = std::chrono::steady_clock::now() + std::chrono::seconds(5);

		while(run)
		{
			if ((sendUpdateError) && (std::chrono::steady_clock::now() >= updateErrorTime))
			{
				sendUpdateError = false;
				const string error = string("data: command=error;status=") + Languages::GetText(Languages::TextRailControlUpdateAvailable) + "\r\n\r\n";
				ret = connection->Send(error);
				if (ret < 0)
				{
					return;
				}
			}

			string s;
			bool ok = server.NextUpdate(updateID, s);
			if (!ok)
			{
				// FIXME: use signaling instead of sleep
				Utils::Utils::SleepForMilliseconds(100);
				continue;
			}

			string reply("id: ");
			reply += to_string(updateID);
			reply += "\r\n";
			reply += s;
			reply += "\r\n\r\n";

			++updateID;

			ret = connection->Send(reply);
			if (ret < 0)
			{
				return;
			}
		}

		// on shutdown send the remaining updates (e.g. the shutdown message) before closing the connection
		string s;
		while (server.NextUpdate(updateID, s))
		{
			string reply("id: ");
			reply += to_string(updateID);
			reply += "\r\n";
			reply += s;
			reply += "\r\n\r\n";

			++updateID;

			ret = connection->Send(reply);
			if (ret < 0)
			{
				return;
			}
		}
	}

	void WebClient::PrintMainHTML() {
		// handle base request
		HtmlTag body("body");
		body.AddAttribute("onload", "startUp();");
		body.AddId("body");

		map<string,string> buttonArguments;

		HtmlTag menu("div");
		menu.AddClass("menu");
		HtmlTag menuMain("div");
		menuMain.AddClass("menu_main");
		menuMain.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polygon points=\"16,1.5 31,1.5 31,25.5 16,25.5\" fill=\"white\" style=\"stroke:black;stroke-width:1;\"/><polygon points=\"21,11.5 31,1.5 31,25.5 21,35.5\" fill=\"black\" style=\"stroke:black;stroke-width:1;\"/><polygon points=\"1,11 8.5,11 8.5,6 16,13.5 8.5,21 8.5,16 1,16\"/></svg>", "askshutdown", Languages::TextExitRailControl));
		menuMain.AddChildTag(HtmlTagButtonCommandToggle("<svg width=\"36\" height=\"36\"><polyline points=\"13.5,9.8 12.1,10.8 10.8,12.1 9.8,13.5 9.1,15.1 8.7,16.8 8.5,18.5 8.7,20.2 9.1,21.9 9.8,23.5 10.8,24.9 12.1,26.2 13.5,27.2 15.1,27.9 16.8,28.3 18.5,28.5 20.2,28.3 21.9,27.9 23.5,27.2 24.9,26.2 26.2,24.9 27.2,23.5 27.9,21.9 28.3,20.2 28.5,18.5 28.3,16.8 27.9,15.1 27.2,13.5 26.2,12.1 24.9,10.8 23.5,9.8\" stroke=\"black\" stroke-width=\"3\" fill=\"none\"/><polyline points=\"18.5,3.5 18.5,16\" stroke=\"black\" stroke-width=\"3\" fill=\"none\"/></svg>", "booster", manager.Booster(), Languages::TextTurningBoosterOnOrOff).AddClass("button_booster"));
		menuMain.AddChildTag(HtmlTagButtonCommand("<svg width=\"36\" height=\"36\"><polyline points=\"2,12 2,11 11,2 26,2 35,11 35,26 26,35 11,35 2,26 2,12\" stroke=\"black\" stroke-width=\"1\" fill=\"red\"/><text x=\"4\" y=\"22\" fill=\"white\" font-size=\"11\">STOP</text></svg>", "stopallimmediately", Languages::TextStopAllLocos));
		menuMain.AddChildTag(HtmlTagButtonCommandToggle("<svg width=\"36\" height=\"36\"><polygon points=\"4,13 12,13 21,5 21,31 12,23 4,23\" fill=\"black\"/><line x1=\"25\" y1=\"13\" x2=\"34\" y2=\"23\" stroke=\"black\" stroke-width=\"3\"/><line x1=\"34\" y1=\"13\" x2=\"25\" y2=\"23\" stroke=\"black\" stroke-width=\"3\"/></svg>", "globalmute", manager.GlobalMute(), Languages::TextLocoFunctionIconNoSound).AddClass("button_globalmute"));
		menuMain.AddChildTag(HtmlTagButtonCommand("<svg width=\"36\" height=\"36\"><polygon points=\"17,36 17,28 15,28 10,23 10,5 15,0 21,0 26,5 26,23 21,28 19,28 19,36\" fill=\"black\" /><circle cx=\"18\" cy=\"8\" r=\"4\" fill=\"red\" /><circle cx=\"18\" cy=\"20\" r=\"4\" fill=\"darkgray\" /></svg>", "stopall", Languages::TextSetAllLocosToManualMode));
		menuMain.AddChildTag(HtmlTagButtonCommand("<svg width=\"36\" height=\"36\"><polygon points=\"17,36 17,28 15,28 10,23 10,5 15,0 21,0 26,5 26,23 21,28 19,28 19,36\" fill=\"black\" /><circle cx=\"18\" cy=\"8\" r=\"4\" fill=\"darkgray\" /><circle cx=\"18\" cy=\"20\" r=\"4\" fill=\"green\" /></svg>", "startall", Languages::TextSetAllLocosToAutomode));
		menuMain.AddChildTag(HtmlTag().AddContent("&nbsp;&nbsp;"));
		menu.AddChildTag(menuMain);

		HtmlTag menuAdd("div");
		menuAdd.AddClass("menu_add");
		menuAdd.AddChildTag(HtmlTagButtonCommandFullScreen());
		menuAdd.AddChildTag(HtmlTag().AddContent("&nbsp;&nbsp;"));
		menuAdd.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><circle r=\"7\" cx=\"14\" cy=\"14\" fill=\"black\" /><line x1=\"14\" y1=\"5\" x2=\"14\" y2=\"23\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"9.5\" y1=\"6.2\" x2=\"18.5\" y2=\"21.8\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"6.2\" y1=\"9.5\" x2=\"21.8\" y2=\"18.5\" stroke-width=\"2\" stroke=\"black\" /><line y1=\"14\" x1=\"5\" y2=\"14\" x2=\"23\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"9.5\" y1=\"21.8\" x2=\"18.5\" y2=\"6.2\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"6.2\" y1=\"18.5\" x2=\"21.8\" y2=\"9.5\" stroke-width=\"2\" stroke=\"black\" /><circle r=\"5\" cx=\"14\" cy=\"14\" fill=\"white\" /><circle r=\"4\" cx=\"24\" cy=\"24\" fill=\"black\" /><line x1=\"18\" y1=\"24\" x2=\"30\" y2=\"24\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"28.2\" y1=\"28.2\" x2=\"19.8\" y2=\"19.8\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"24\" y1=\"18\" x2=\"24\" y2=\"30\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"19.8\" y1=\"28.2\" x2=\"28.2\" y2=\"19.8\" stroke-width=\"2\" stroke=\"black\" /><circle r=\"2\" cx=\"24\" cy=\"24\" fill=\"white\" /></svg>", "settingsedit", Languages::TextEditSettings));
		menuAdd.AddChildTag(HtmlTag().AddContent("&nbsp;&nbsp;"));
		if (manager.CanHandle(Hardware::CapabilityProgram))
		{
			menuAdd.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,5 35,5\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"1,16 35,16\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"3,3 3,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"6,3 6,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"9,3 9,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"12,3 12,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"15,3 15,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"18,3 18,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"21,3 21,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"24,3 24,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"27,3 27,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"30,3 30,18\" stroke=\"black\" stroke-width=\"1\" /><polyline points=\"33,3 33,18\" stroke=\"black\" stroke-width=\"1\" /><text x=\"3\" y=\"31\" fill=\"black\" >Prog</text></svg>", "program", Languages::TextProgrammer));
			menuAdd.AddChildTag(HtmlTag().AddContent("&nbsp;&nbsp;"));
		}
		menu.AddChildTag(menuAdd);

		HtmlTag menuConfigButton("div");
		menuConfigButton.AddClass("menu_configbutton");
		menuConfigButton.AddId("menu_configbutton");
		menuConfigButton.AddChildTag(HtmlTagButton("<svg width=\"36\" height=\"36\"><polyline points=\"5,11 31,11\" stroke=\"black\" stroke-width=\"3\"/><polyline points=\"5,18 31,18\" stroke=\"black\" stroke-width=\"3\"/><polyline points=\"5,25 31,25\" stroke=\"black\" stroke-width=\"3\"/></svg>", "showmenuconfig", Languages::TextConfigMenu).AddAttribute("onclick", "showMenuConfig(); return false;").AddClass("button_menuconfig"));
		menuConfigButton.AddChildTag(HtmlTag().AddContent("&nbsp;&nbsp;"));
		menu.AddChildTag(menuConfigButton);

		HtmlTag menuConfig("div");
		menuConfig.AddClass("menu_config");
		menuConfig.AddId("menu_config");
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polygon points=\"11,1.5 26,1.5 26,35.5 11,35.5\" fill=\"white\" style=\"stroke:black;stroke-width:1;\"/><polygon points=\"14,4.5 23,4.5 23,8.5 14,8.5\" fill=\"white\" style=\"stroke:black;stroke-width:1;\"/><circle cx=\"15.5\" cy=\"12\" r=\"1\" fill=\"black\"/><circle cx=\"18.5\" cy=\"12\" r=\"1\" fill=\"black\"/><circle cx=\"21.5\" cy=\"12\" r=\"1\" fill=\"black\"/><circle cx=\"15.5\" cy=\"15\" r=\"1\" fill=\"black\"/><circle cx=\"18.5\" cy=\"15\" r=\"1\" fill=\"black\"/><circle cx=\"21.5\" cy=\"15\" r=\"1\" fill=\"black\"/><circle cx=\"15.5\" cy=\"18\" r=\"1\" fill=\"black\"/><circle cx=\"18.5\" cy=\"18\" r=\"1\" fill=\"black\"/><circle cx=\"21.5\" cy=\"18\" r=\"1\" fill=\"black\"/><circle cx=\"15.5\" cy=\"21\" r=\"1\" fill=\"black\"/><circle cx=\"18.5\" cy=\"21\" r=\"1\" fill=\"black\"/><circle cx=\"21.5\" cy=\"21\" r=\"1\" fill=\"black\"/><circle cx=\"18.5\" cy=\"28.5\" r=\"5\" fill=\"black\"/></svg>", "controllist", Languages::TextEditControls));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"0,25 35,25\" fill=\"none\" stroke=\"black\"/><polygon points=\"35,22 6,22 5,19 8,10 35,10\" stroke=\"black\" fill=\"black\"/><polygon points=\"10,12 15,12 15,15 9,15\" fill=\"white\"/><polyline points=\"16,9 20,7 16,5\" stroke=\"black\" fill=\"none\"/><circle cx=\"12\" cy=\"22\" r=\"3\"/><circle cx=\"20\" cy=\"22\" r=\"3\"/></svg>", "locolist", Languages::TextEditLocos));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"0,25 35,25\" fill=\"none\" stroke=\"black\"/><polygon points=\"0,22 0,10 12,10 15,19 14,22\" stroke=\"black\" fill=\"black\"/><polygon points=\"10,12 11,15 5,15 5,12\" fill=\"white\"/><polyline points=\"8,9 4,7 8,5\" stroke=\"black\" fill=\"none\"/><circle cx=\"8\" cy=\"22\" r=\"3\"/><circle cx=\"0\" cy=\"22\" r=\"3\"/><polygon points=\"35,22 21,22 20,19 23,10 35,10\" stroke=\"black\" fill=\"black\"/><polygon points=\"25,12 30,12 30,15 24,15\" fill=\"white\"/><polyline points=\"27,9 31,7 27,5\" stroke=\"black\" fill=\"none\"/><circle cx=\"27\" cy=\"22\" r=\"3\"/><circle cx=\"35\" cy=\"22\" r=\"3\"/><polyline points=\"0,20 35,20\" fill=\"none\" stroke=\"black\"/></svg>", "multipleunitlist", Languages::TextEditMultipleUnits));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polygon points=\"2,31 26,31 35,21 11,21\" fill=\"white\" stroke=\"black\"/><polygon points=\"2,26 26,26 35,16 11,16\" fill=\"white\" stroke=\"black\"/><polygon points=\"2,21 26,21 35,11 11,11\" fill=\"white\" stroke=\"black\"/><polygon points=\"2,16 26,16 35,6 11,6\" fill=\"white\" stroke=\"black\"/></svg>", "layerlist", Languages::TextEditLayers));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,12 35,12\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"1,23 35,23\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"3,10 3,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"6,10 6,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"9,10 9,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"12,10 12,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"15,10 15,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"18,10 18,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"21,10 21,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"24,10 24,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"27,10 27,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"30,10 30,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"33,10 33,25\" stroke=\"black\" stroke-width=\"1\"/></svg>", "tracklist", Languages::TextEditTracks));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,12 17,12\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"1,23 17,23\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"19,12 35,12\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"19,23 35,23\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"3,10 3,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"6,10 6,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"9,10 9,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"12,10 12,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"15,10 15,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"21,10 21,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"24,10 24,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"27,10 27,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"30,10 30,25\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"33,10 33,25\" stroke=\"black\" stroke-width=\"1\"/></svg>", "clusterlist", Languages::TextEditClusters));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,20 7.1,19.5 13,17.9 18.5,15.3 23.5,11.8 27.8,7.5\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"1,28 8.5,27.3 15.7,25.4 22.5,22.2 28.6,17.9 33.9,12.6\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"1,20 35,20\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"1,28 35,28\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"3,18 3,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"6,18 6,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"9,17 9,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"12,16 12,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"15,15 15,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"18,13 18,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"21,12 21,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"24,9 24,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"27,17 27,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"30,18 30,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"33,18 33,30\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"24,9 32,17\" stroke=\"black\" stroke-width=\"1\"/><polyline points=\"26,7 34,15\" stroke=\"black\" stroke-width=\"1\"/></svg>", "switchlist", Languages::TextEditSwitches));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polygon points=\"17,36 17,28 15,28 10,23 10,5 15,0 21,0 26,5 26,23 21,28 19,28 19,36\" fill=\"black\" /><circle cx=\"18\" cy=\"8\" r=\"4\" fill=\"red\" /><circle cx=\"18\" cy=\"20\" r=\"4\" fill=\"green\" /></svg>", "signallist", Languages::TextEditSignals));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,20 10,20 30,15\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"28,17 28,20 34,20\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/></svg>", "accessorylist", Languages::TextEditAccessories));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"1,25 35,25\" fill=\"none\" stroke=\"black\"/><polygon points=\"4,25 4,23 8,23 8,25\" fill=\"black\" stroke=\"black\"/><polygon points=\"35,22 16,22 15,19 18,10 35,10\" stroke=\"black\" fill=\"black\"/><polygon points=\"20,12 25,12 25,15 19,15\" fill=\"white\"/><polyline points=\"26,10 30,8 26,6\" stroke=\"black\" fill=\"none\"/><circle cx=\"22\" cy=\"22\" r=\"3\"/><circle cx=\"30\" cy=\"22\" r=\"3\"/></svg>", "feedbacklist", Languages::TextEditFeedbacks));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><polyline points=\"5,34 15,1\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"31,34 21,1\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"18,34 18,30\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"18,24 18,20\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"18,14 18,10\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/><polyline points=\"18,4 18,1\" stroke=\"black\" stroke-width=\"1\" fill=\"none\"/></svg>", "routelist", Languages::TextEditRoutes));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><text x=\"4\" y=\"22\" fill=\"black\" font-size=\"15\">1 2</text></svg>", "counterlist", Languages::TextEditCounters));
		menuConfig.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><text x=\"4\" y=\"22\" fill=\"black\" font-size=\"15\">Text</text></svg>", "textlist", Languages::TextEditTexts));
		menu.AddChildTag(menuConfig);

		body.AddChildTag(menu);

		const unsigned int MaxNumberOfLocoControls = 5;
		for (unsigned int numberOfLocoControl = 1; numberOfLocoControl <= MaxNumberOfLocoControls; ++numberOfLocoControl)
		{
			const string numberOfLocoControlText = to_string(numberOfLocoControl);
			HtmlTag locoContainer("div");
			locoContainer.AddClass("loco_container");
			locoContainer.AddId("loco_container_" + numberOfLocoControlText);

			HtmlTag locoSelector("div");
			locoSelector.AddClass("loco_selector");
			locoSelector.AddClass("loco_selector_" + numberOfLocoControlText);
			locoSelector.AddId("loco_selector_" + numberOfLocoControlText);
			locoSelector.AddChildTag(html.HtmlTagLocoSelector(numberOfLocoControlText));
			locoContainer.AddChildTag(locoSelector);

			HtmlTag loco("div");
			loco.AddClass("loco");
			loco.AddClass("loco_" + numberOfLocoControlText);
			loco.AddId("loco_" + numberOfLocoControlText);
			locoContainer.AddChildTag(loco);
			if (numberOfLocoControl > 1)
			{
				locoContainer.AddClass("hidden");
			}
			body.AddChildTag(locoContainer);
		}
		body.AddChildTag(HtmlTag("div").AddClass("layer_selector").AddId("layer_selector").AddChildTag(html.HtmlTagLayerSelector()));
		body.AddChildTag(HtmlTag("div").AddClass("layout").AddId("layout")
			.AddAttribute("oncontextmenu", "loadLayoutContext(event);")
			);
		body.AddChildTag(HtmlTag("div").AddClass("reduce_locos").AddId("reduce_locos").AddContent("&lt;").AddAttribute("onclick", "reduceLocos(); return false;"));
		body.AddChildTag(HtmlTag("div").AddClass("extend_locos").AddId("extend_locos").AddContent("&gt;").AddAttribute("onclick", "extendLocos(); return false;"));
		body.AddChildTag(HtmlTag("div").AddClass("clock").AddId("clock").AddContent("<object data=\"/clock.svg\" class=\"clock2\" type=\"image/svg+xml\"></object>"));
		body.AddChildTag(HtmlTag("div").AddClass("status").AddId("status"));
		body.AddChildTag(HtmlTag("div").AddClass("popup").AddId("popup"));
		body.AddChildTag(HtmlTag("div").AddClass("infobox").AddId("infobox"));

		body.AddChildTag(HtmlTag("div").AddClass("contextmenu").AddId("layout_context")
			.AddChildTag(HtmlTag("ul").AddClass("contextentries")
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddTrack)).AddAttribute("onClick", "loadPopup('/?cmd=trackedit&track=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddSwitch)).AddAttribute("onClick", "loadPopup('/?cmd=switchedit&switch=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddSignal)).AddAttribute("onClick", "loadPopup('/?cmd=signaledit&signal=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddAccessory)).AddAttribute("onClick", "loadPopup('/?cmd=accessoryedit&accessory=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddContent(Languages::GetText(Languages::TextAddFeedback)).AddAttribute("onClick", "loadPopup('/?cmd=feedbackedit&feedback=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddRoute)).AddAttribute("onClick", "loadPopup('/?cmd=routeedit&route=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddText)).AddAttribute("onClick", "loadPopup('/?cmd=textedit&text=0');"))
			.AddChildTag(HtmlTag("li").AddClass("contextentry").AddClass("real_layer_only").AddContent(Languages::GetText(Languages::TextAddCounter)).AddAttribute("onClick", "loadPopup('/?cmd=counteredit&counter=0');"))
			));

		connection->Send(ResponseHtmlFull("RailControl", body));
	}
}} // namespace Server::Web
