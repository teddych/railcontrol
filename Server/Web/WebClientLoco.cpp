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

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

#include "DataModel/DataModel.h"
#include "DataModel/LocoConfig.h"
#include "DataModel/LocoFunctions.h"
#include "DataModel/ObjectIdentifier.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonCommand.h"
#include "Server/Web/HtmlTagButtonCommandPressRelease.h"
#include "Server/Web/HtmlTagButtonCommandToggle.h"
#include "Server/Web/HtmlTagButtonCommandWide.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopup.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagImage.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputImageWithLabel.h"
#include "Server/Web/HtmlTagInputIntegerWithLabel.h"
#include "Server/Web/HtmlTagInputSliderLocoSpeed.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/WebClientLoco.h"
#include "Server/Web/WebClientStatic.h"
#include "Utils/Utils.h"

using namespace DataModel;
using std::map;
using std::string;
using std::to_string;
using std::vector;

namespace Server { namespace Web
{
	void WebClientLoco::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("loco", [this](const Arguments& arguments) { HandleLoco(arguments); });
		commands.Add("locospeed", [this](const Arguments& arguments) { HandleLocoBaseSpeed(arguments); });
		commands.Add("locoorientation", [this](const Arguments& arguments) { HandleLocoBaseOrientation(arguments); });
		commands.Add("locofunction", [this](const Arguments& arguments) { HandleLocoFunction(arguments); });
		commands.Add("locoedit", [this](const Arguments& arguments) { HandleLocoEdit(arguments); });
		commands.AddWithPostFile("locosave", [this](const Arguments& arguments, const string& postFile) { HandleLocoSave(arguments, postFile); });
		commands.Add("locolist", [this](const Arguments&) { HandleLocoList(); });
		commands.Add("locoaskdelete", [this](const Arguments& arguments) { HandleLocoAskDelete(arguments); });
		commands.Add("locodelete", [this](const Arguments& arguments) { HandleLocoDelete(arguments); });
		commands.Add("locorelease", [this](const Arguments& arguments) { HandleLocoRelease(arguments); });
		commands.Add("locoaddtimetable", [this](const Arguments& arguments) { HandleLocoAddTimeTable(arguments); });
		commands.Add("locoselector", [this](const Arguments& arguments) { HandleLocoSelector(arguments); });
		commands.Add("checklocoaddress", [this](const Arguments& arguments) { HandleCheckLocoAddress(arguments); });
	}

	void WebClientLoco::HandleCheckLocoAddress(const map<string, string>& arguments)
	{
		const ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		const Protocol protocol = static_cast<Protocol>(Utils::Utils::GetIntegerMapEntry(arguments, "protocol", ProtocolNone));
		const Address address = Utils::Utils::GetIntegerMapEntry(arguments, "address", AddressNone);
		// the edited loco is excluded
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		client.ReplyHtmlWithHeader(html.HtmlTagLocoAddressUsed(controlID, protocol, address, locoID));
	}

	void WebClientLoco::HandleLocoBaseSpeed(const map<string, string>& arguments)
	{
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const Speed speed = Utils::Utils::GetIntegerMapEntry(arguments, "speed", MinSpeed);

		const ObjectIdentifier locoBaseIdentifier(WebClientStatic::LocoIdToObjectIdentifier(locoID));

		manager.LocoBaseSpeed(ControlTypeWebServer, locoBaseIdentifier, speed);

		client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLocoSpeedIs, manager.GetLocoBaseName(locoBaseIdentifier), speed);
	}

	void WebClientLoco::HandleLocoBaseOrientation(const map<string, string>& arguments)
	{
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const Orientation orientation = (Utils::Utils::GetBoolMapEntry(arguments, "on") ? OrientationRight : OrientationLeft);

		const ObjectIdentifier locoBaseIdentifier(WebClientStatic::LocoIdToObjectIdentifier(locoID));

		manager.LocoBaseOrientation(ControlTypeWebServer, locoBaseIdentifier, orientation);

		client.ReplyHtmlWithHeaderAndParagraph(orientation == OrientationLeft ? Languages::TextLocoDirectionOfTravelIsLeft : Languages::TextLocoDirectionOfTravelIsRight, manager.GetLocoBaseName(locoBaseIdentifier));
	}

	void WebClientLoco::HandleLocoFunction(const map<string, string>& arguments)
	{
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const DataModel::LocoFunctionIcon function = static_cast<LocoFunctionIcon>(Utils::Utils::GetIntegerMapEntry(arguments, "function", 0));
		const DataModel::LocoFunctionState state = static_cast<DataModel::LocoFunctionState>(Utils::Utils::GetBoolMapEntry(arguments, "on"));

		const ObjectIdentifier locoBaseIdentifier(WebClientStatic::LocoIdToObjectIdentifier(locoID));

		manager.LocoBaseFunctionState(ControlTypeWebServer, locoBaseIdentifier, function, state);

		client.ReplyHtmlWithHeaderAndParagraph(state ? Languages::TextLocoFunctionIsOn : Languages::TextLocoFunctionIsOff, manager.GetLocoBaseName(locoBaseIdentifier), function);
	}

	void WebClientLoco::HandleLocoRelease(const map<string, string>& arguments)
	{
		bool ret = false;
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		if (locoID != LocoNone)
		{
			ret = manager.LocoRelease(locoID);
		}
		else
		{
			TrackID trackID = static_cast<TrackID>(Utils::Utils::GetIntegerMapEntry(arguments, "track", TrackNone));
			ret = manager.LocoBaseReleaseOnTrack(trackID);
		}
		client.ReplyHtmlWithHeaderAndParagraph(ret ? "Loco released" : "Loco not released");
	}

	void WebClientLoco::HandleLocoAddTimeTable(const map<string, string>& arguments)
	{
		const TrackID trackID = Utils::Utils::GetIntegerMapEntry(arguments, "track", TrackNone);
		const ObjectIdentifier locoBaseIdentifier = manager.GetLocoBaseIdentifierOfTrack(trackID);
		const RouteID routeID = static_cast<RouteID>(Utils::Utils::GetIntegerMapEntry(arguments, "route"));
		const bool automode = Utils::Utils::GetStringMapEntry(arguments, "followup", "manual").compare("automode") == 0;
		bool ret = manager.LocoBaseAddTimeTable(locoBaseIdentifier, routeID, automode);
		manager.TrackStartLocoBase(trackID);
		client.ReplyHtmlWithHeaderAndParagraph(ret ? "Route added" : "Route not added");
	}

	void WebClientLoco::HandleLocoEdit(const map<string, string>& arguments)
	{
		HtmlTag content;
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlNone);
		if (controlID == ControlNone)
		{
			controlID = manager.GetPossibleControlForLoco();
		}
		string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
		Protocol protocol = ProtocolNone;
		Address address = AddressDefault;
		Address serverAddress = AddressNone;
		string name = Languages::GetText(Languages::TextNew);
		bool pushpull = false;
		Length length = 0;
		Speed maxSpeed = MaxSpeed;
		Speed travelSpeed = DefaultTravelSpeed;
		Speed reducedSpeed = DefaultReducedSpeed;
		Speed creepingSpeed = DefaultCreepingSpeed;
		Propulsion propulsion = PropulsionOther;
		TrainType trainType = TrainTypeOther;
		bool hasImage = false;
		LocoFunctionEntry locoFunctions[NumberOfLocoFunctions];

		if (locoID != LocoNone)
		{
			// existing loco
			const LocoConfig loco = manager.GetLoco(locoID);
			if (loco.GetLocoID() == locoID)
			{
				controlID = loco.GetControlID();
				matchKey = loco.GetMatchKey();
				protocol = loco.GetProtocol();
				address = loco.GetAddress();
				serverAddress = loco.GetServerAddress();
				name = loco.GetName();
				pushpull = loco.GetPushpull();
				length = loco.GetLength();
				maxSpeed = loco.GetMaxSpeed();
				travelSpeed = loco.GetTravelSpeed();
				reducedSpeed = loco.GetReducedSpeed();
				creepingSpeed = loco.GetCreepingSpeed();
				propulsion = loco.GetPropulsion();
				trainType = loco.GetTrainType();
				hasImage = !loco.GetImage().empty();
				loco.GetFunctionStates(locoFunctions);
			}
		}
		else if (controlID != ControlNone)
		{
			// loco from hardware database
			DataModel::LocoConfig loco = manager.GetLocoOfConfigByMatchKey(controlID, matchKey);

			if ((loco.GetControlID() == controlID) && (loco.GetMatchKey() == matchKey))
			{
				protocol = loco.GetProtocol();
				address = loco.GetAddress();
				name = loco.GetName();
				loco.GetFunctionStates(locoFunctions);
			}
		}
		// else new loco

		content.AddChildTag(HtmlTag("h1").AddContent(name).AddId("popup_title"));
		HtmlTag tabMenu("div");
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("basic", Languages::TextBasic, true));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("functions", Languages::TextFunctions));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("automode", Languages::TextAutomode));
		content.AddChildTag(tabMenu);

		HtmlTag formContent("form");
		formContent.AddId("editform");
		formContent.AddAttribute("enctype", "multipart/form-data");
		formContent.AddChildTag(HtmlTagInputHidden("cmd", "locosave"));
		formContent.AddChildTag(HtmlTagInputHidden("loco", to_string(locoID)));

		HtmlTag basicContent("div");
		basicContent.AddId("tab_basic");
		basicContent.AddClass("tab_content");
		basicContent.AddChildTag(HtmlTagInputTextWithLabel("name", Languages::TextName, name).AddAttribute("onkeyup", "updateName();"));
		basicContent.AddChildTag(html.HtmlTagControlLoco(controlID, locoID));
		basicContent.AddChildTag(HtmlTag("div").AddId("select_protocol").AddChildTag(html.HtmlTagMatchKeyProtocolLoco(controlID, matchKey, protocol)));
		HtmlTagInputIntegerWithLabel addressTag("address", Languages::TextAddress, address, 1, 9999);
		addressTag.AddAttribute("onchange", "checkLocoAddress();");
		addressTag.AddAttribute("onkeyup", "checkLocoAddress();");
		basicContent.AddChildTag(addressTag);
		basicContent.AddChildTag(HtmlTag("div").AddId("address_used").AddChildTag(html.HtmlTagLocoAddressUsed(controlID, protocol, address, locoID)));
		if (manager.IsServerEnabled())
		{
			basicContent.AddChildTag(HtmlTagInputIntegerWithLabel("serveraddress", Languages::TextServerAddress, serverAddress, 0, 9999));
		}
		basicContent.AddChildTag(HtmlTagInputIntegerWithLabel("length", Languages::TextTrainLength, length, 0, 99999));
		basicContent.AddChildTag(WebClientStatic::HtmlTagSelectPropulsion(propulsion));
		basicContent.AddChildTag(WebClientStatic::HtmlTagSelectTrainType(trainType));
		basicContent.AddChildTag(HtmlTagInputImageWithLabel("image", Languages::TextImage));
		if (hasImage)
		{
			basicContent.AddChildTag(HtmlTagImage("/images/locos/" + to_string(locoID) + "/", name));
		}
		formContent.AddChildTag(basicContent);

		formContent.AddChildTag(WebClientStatic::HtmlTagTabFunctions(locoFunctions));

		formContent.AddChildTag(WebClientStatic::HtmlTagTabAutomode(pushpull, maxSpeed, travelSpeed, reducedSpeed, creepingSpeed));

		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(formContent));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	string WebClientLoco::ReformatLocoImage(const string& image,
		const unsigned int width,
		const unsigned int height,
		bool& success)
	{
		success = true;
		if (image.empty())
		{
			return image;
		}

		success = false;
		char inputTemplate[] = "/tmp/railcontrol-loco-image-in-XXXXXX";
		char outputTemplate[] = "/tmp/railcontrol-loco-image-out-XXXXXX";
		const int inputFile = mkstemp(inputTemplate);
		const int outputFile = mkstemp(outputTemplate);
		if ((inputFile < 0) || (outputFile < 0))
		{
			if (inputFile >= 0)
			{
				close(inputFile);
				remove(inputTemplate);
			}
			if (outputFile >= 0)
			{
				close(outputFile);
				remove(outputTemplate);
			}
			return image;
		}

		close(inputFile);
		close(outputFile);
		{
			std::ofstream input(inputTemplate, std::ios::binary);
			if (!input.is_open())
			{
				remove(inputTemplate);
				remove(outputTemplate);
				return image;
			}
			input.write(image.data(), image.size());
		}

		const string imageSize = to_string(width) + "x" + to_string(height);
		const string commandArguments = " \"" + string(inputTemplate) + "\" -auto-orient -resize \"" + to_string(width) + "x>\" -gravity center -crop " + imageSize + "+0+0 +repage \"png:" + string(outputTemplate) + "\"";
		int ret = system(("magick" + commandArguments).c_str());
		if (ret != 0)
		{
			ret = system(("convert" + commandArguments).c_str());
		}

		string reformattedImage;
		if (ret == 0)
		{
			std::ifstream output(outputTemplate, std::ios::binary);
			if (output.is_open())
			{
				std::ostringstream buffer;
				buffer << output.rdbuf();
				reformattedImage = buffer.str();
			}
		}

		remove(inputTemplate);
		remove(outputTemplate);
		if (reformattedImage.empty())
		{
			return image;
		}

		success = true;
		return reformattedImage;
	}

	void WebClientLoco::HandleLocoSave(const map<string, string>& arguments, const string& postFile)
	{
		const LocoID locoId = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const string name = Utils::Utils::GetStringMapEntry(arguments, "name", Languages::GetText(Languages::TextLoco));
		const ControlID controlId = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		const string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
		const Protocol protocol = static_cast<Protocol>(Utils::Utils::GetIntegerMapEntry(arguments, "protocol", ProtocolNone));
		const Address address = Utils::Utils::GetIntegerMapEntry(arguments, "address", AddressDefault);
		const Address serverAddress = Utils::Utils::GetIntegerMapEntry(arguments, "serveraddress", AddressNone);
		const Length length = Utils::Utils::GetIntegerMapEntry(arguments, "length", 0);
		const bool pushpull = Utils::Utils::GetBoolMapEntry(arguments, "pushpull", false);
		const Speed maxSpeed = Utils::Utils::GetIntegerMapEntry(arguments, "maxspeed", MaxSpeed);
		Speed travelSpeed = Utils::Utils::GetIntegerMapEntry(arguments, "travelspeed", DefaultTravelSpeed);
		if (travelSpeed > maxSpeed)
		{
			travelSpeed = maxSpeed;
		}
		Speed reducedSpeed = Utils::Utils::GetIntegerMapEntry(arguments, "reducedspeed", DefaultReducedSpeed);
		if (reducedSpeed > travelSpeed)
		{
			reducedSpeed = travelSpeed;
		}
		Speed creepingSpeed = Utils::Utils::GetIntegerMapEntry(arguments, "creepingspeed", DefaultCreepingSpeed);
		if (creepingSpeed > reducedSpeed)
		{
			creepingSpeed = reducedSpeed;
		}
		const Propulsion propulsion = static_cast<Propulsion>(Utils::Utils::GetIntegerMapEntry(arguments, "propulsion", PropulsionOther));
		const TrainType type = static_cast<TrainType>(Utils::Utils::GetIntegerMapEntry(arguments, "type", TrainTypeOther));

		vector<DataModel::LocoFunctionEntry> locoFunctions;
		DataModel::LocoFunctionEntry locoFunctionEntry;
		for (DataModel::LocoFunctionNr nr = 0; nr < NumberOfLocoFunctions; ++nr)
		{
			string nrString = "f" + to_string(nr) + "_";
			locoFunctionEntry.nr = nr;
			locoFunctionEntry.type = static_cast<DataModel::LocoFunctionType>(Utils::Utils::GetIntegerMapEntry(arguments, nrString + "type", DataModel::LocoFunctionTypeNone));
			if (locoFunctionEntry.type == DataModel::LocoFunctionTypeNone)
			{
				continue;
			}
			locoFunctionEntry.icon = static_cast<DataModel::LocoFunctionIcon>(Utils::Utils::GetIntegerMapEntry(arguments, nrString + "icon", DataModel::LocoFunctionIconNone));
			if (locoFunctionEntry.type == DataModel::LocoFunctionTypeTimer)
			{
				locoFunctionEntry.timer = Utils::Utils::GetIntegerMapEntry(arguments, nrString + "timer", 1);
				if (locoFunctionEntry.timer == 0)
				{
					locoFunctionEntry.timer = 1;
				}
			}
			else
			{
				locoFunctionEntry.timer = 0;
			}
			locoFunctions.push_back(locoFunctionEntry);
		}

		string result;
		bool imageSuccess = true;
		bool cs2ImageSuccess = true;
		const string image = ReformatLocoImage(postFile, 235, 100, imageSuccess);
		const string cs2image = ReformatLocoImage(postFile, 128, 48, cs2ImageSuccess);
		const bool imageScaled = (imageSuccess && cs2ImageSuccess);

		DataModel::LocoConfig locoConfig(LocoTypeLoco);
		locoConfig.SetLocoID(locoId);
		locoConfig.SetName(name);
		locoConfig.SetControlID(controlId);
		locoConfig.SetMatchKey(matchKey);
		locoConfig.SetProtocol(protocol);
		locoConfig.SetAddress(address);
		locoConfig.SetServerAddress(serverAddress);
		locoConfig.SetLength(length);
		locoConfig.SetPushpull(pushpull);
		locoConfig.SetMaxSpeed(maxSpeed);
		locoConfig.SetTravelSpeed(travelSpeed);
		locoConfig.SetReducedSpeed(reducedSpeed);
		locoConfig.SetCreepingSpeed(creepingSpeed);
		locoConfig.SetPropulsion(propulsion);
		locoConfig.SetTrainType(type);
		locoConfig.SetImage(image);
		locoConfig.SetCs2Image(cs2image);
		locoConfig.SetFunctionStates(locoFunctions);
		if (!manager.LocoSave(locoConfig, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		if (!imageScaled)
		{
			logger->Warning(Languages::TextLocoSavedImageNotScaled, name);
			client.ReplyResponse(WebClientReply::ResponseWarning, Languages::TextLocoSavedImageNotScaled, name);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextLocoSaved, name);
	}

	void WebClientLoco::HandleLocoList()
	{
		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextLocos));
		HtmlTag table("table");
		const map<string,LocoConfig> locoList = manager.LocoConfigsByName();
		for (const std::pair<const string,LocoConfig>& loco : locoList)
		{
			const LocoConfig& locoConfig = loco.second;
			HtmlTag row("tr");
			row.AddChildTag(HtmlTag("td").AddContent(loco.first));
			row.AddChildTag(HtmlTag("td").AddContent(WebClientHtml::ProtocolName(locoConfig.GetProtocol())));
			row.AddChildTag(HtmlTag("td").AddContent(to_string(locoConfig.GetAddress())));
			const LocoID locoId = locoConfig.GetLocoID();
			const string& locoIdString = to_string(locoId);
			map<string,string> locoArgument;
			locoArgument["loco"] = locoIdString;
			if (locoId == LocoNone)
			{
				locoArgument["control"] = to_string(locoConfig.GetControlID());
				locoArgument["matchkey"] = locoConfig.GetMatchKey();
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextImport, "locoedit_0", locoArgument, "locolist")));
				row.AddChildTag(HtmlTag("td").AddContent("&nbsp;"));
				row.AddChildTag(HtmlTag("td").AddContent("&nbsp;"));
			}
			else
			{
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextEdit, "locoedit_" + locoIdString, locoArgument, "locolist")));
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextDelete, "locoaskdelete_" + locoIdString, locoArgument)));
				if (loco.second.IsInUse())
				{
					row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonCommandWide(Languages::TextRelease, "locorelease_" + locoIdString, locoArgument, "hideElement('b_locorelease_" + locoIdString + "');")));
				}
				else
				{
					row.AddChildTag(HtmlTag("td").AddContent("&nbsp;"));
				}
			}
			table.AddChildTag(row);
		}
		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(table));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonPopupWide(Languages::TextNew, "locoedit_0", "locolist"));
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLoco::HandleLocoAskDelete(const map<string, string>& arguments)
	{
		LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);

		if (locoID == LocoNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLocoDoesNotExist);
			return;
		}

		const LocoConfig loco = manager.GetLoco(locoID);
		if (loco.GetLocoID() != locoID)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLocoDoesNotExist);
			return;
		}

		HtmlTag content;
		const string& locoName = loco.GetName();
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextDeleteLoco));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToDelete, locoName));
		content.AddContent(HtmlTag("form").AddId("editform")
			.AddContent(HtmlTagInputHidden("cmd", "locodelete"))
			.AddContent(HtmlTagInputHidden("loco", to_string(locoID))
			));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLoco::HandleLocoDelete(const map<string, string>& arguments)
	{
		LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const LocoConfig loco = manager.GetLoco(locoID);
		if (loco.GetLocoID() != locoID)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextLocoDoesNotExist);
			return;
		}

		const string& name = loco.GetName();
		string result;
		if (!manager.LocoDelete(locoID, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextLocoDeleted, name);
	}

	void WebClientLoco::HandleLocoSelector(const map<string,string>& arguments)
	{
		const unsigned int selector = Utils::Utils::GetIntegerMapEntry(arguments, "selector", 1);
		const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco");
		client.ReplyHtmlWithHeader(html.HtmlTagLocoSelector(to_string(selector), locoID));
	}

	void WebClientLoco::HandleLoco(const map<string, string>& arguments)
	{
		const LocoID locoBaseID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
		const ObjectIdentifier locoBaseIdentifier(WebClientStatic::LocoIdToObjectIdentifier(locoBaseID));
		if (!locoBaseIdentifier.IsSet())
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextPleaseSelectLoco);
			return;
		}
		const ObjectType objectType = locoBaseIdentifier.GetObjectType();
		const ObjectID objectID = locoBaseIdentifier.GetObjectID();
		const LocoConfig locoConfig = (objectType == ObjectTypeLoco ? manager.GetLoco(objectID) : manager.GetMultipleUnit(objectID));
		if (locoConfig.GetLocoID() != objectID)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLocoDoesNotExist);
			return;
		}
		HtmlTag container("div");
		container.AddAttribute("class", "inner_loco");
		container.AddChildTag(HtmlTag("p").AddId("loconame").AddContent(locoConfig.GetName()));
		if (!locoConfig.GetImage().empty())
		{
			container.AddChildTag(HtmlTagImage("/images/locos/" + to_string(objectID) + "/", locoConfig.GetName()));
		}
		unsigned int speed = locoConfig.GetSpeed();
		map<string, string> buttonArguments;
		buttonArguments["loco"] = to_string(locoBaseID);

		string id = "locospeed_" + to_string(locoBaseID);
		container.AddChildTag(HtmlTagInputSliderLocoSpeed(id, MinSpeed, locoConfig.GetMaxSpeed(), speed, locoBaseID));
		buttonArguments["speed"] = to_string(MinSpeed);
		container.AddChildTag(HtmlTagButtonCommand("0", id + "_0", buttonArguments));
		buttonArguments["speed"] = to_string(locoConfig.GetCreepingSpeed());
		container.AddChildTag(HtmlTagButtonCommand("I", id + "_1", buttonArguments));
		buttonArguments["speed"] = to_string(locoConfig.GetReducedSpeed());
		container.AddChildTag(HtmlTagButtonCommand("II", id + "_2", buttonArguments));
		buttonArguments["speed"] = to_string(locoConfig.GetTravelSpeed());
		container.AddChildTag(HtmlTagButtonCommand("III", id + "_3", buttonArguments));
		buttonArguments["speed"] = to_string(locoConfig.GetMaxSpeed());
		container.AddChildTag(HtmlTagButtonCommand("IV", id + "_4", buttonArguments));
		buttonArguments.erase("speed");

		if (locoBaseIdentifier.GetObjectType() == ObjectTypeMultipleUnit)
		{
			id = "multipleunitedit_" + to_string(locoBaseIdentifier.GetObjectID());
			buttonArguments["multipleunit"] = to_string(locoBaseIdentifier.GetObjectID());
		}
		else
		{
			id = "locoedit_" + to_string(locoBaseID);
		}
		container.AddChildTag(HtmlTagButtonPopup("<svg width=\"36\" height=\"36\"><circle r=\"7\" cx=\"14\" cy=\"14\" fill=\"black\" /><line x1=\"14\" y1=\"5\" x2=\"14\" y2=\"23\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"9.5\" y1=\"6.2\" x2=\"18.5\" y2=\"21.8\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"6.2\" y1=\"9.5\" x2=\"21.8\" y2=\"18.5\" stroke-width=\"2\" stroke=\"black\" /><line y1=\"14\" x1=\"5\" y2=\"14\" x2=\"23\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"9.5\" y1=\"21.8\" x2=\"18.5\" y2=\"6.2\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"6.2\" y1=\"18.5\" x2=\"21.8\" y2=\"9.5\" stroke-width=\"2\" stroke=\"black\" /><circle r=\"5\" cx=\"14\" cy=\"14\" fill=\"lightgray\" /><circle r=\"4\" cx=\"24\" cy=\"24\" fill=\"black\" /><line x1=\"18\" y1=\"24\" x2=\"30\" y2=\"24\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"28.2\" y1=\"28.2\" x2=\"19.8\" y2=\"19.8\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"24\" y1=\"18\" x2=\"24\" y2=\"30\" stroke-width=\"2\" stroke=\"black\" /><line x1=\"19.8\" y1=\"28.2\" x2=\"28.2\" y2=\"19.8\" stroke-width=\"2\" stroke=\"black\" /><circle r=\"2\" cx=\"24\" cy=\"24\" fill=\"lightgray\" /></svg>", id, buttonArguments));
		if (locoBaseIdentifier.GetObjectType() == ObjectTypeMultipleUnit)
		{
			buttonArguments.erase("multipleunit");
		}

		id = "locoorientation_" + to_string(locoBaseID);
		container.AddChildTag(HtmlTagButtonCommandToggle("<svg width=\"36\" height=\"36\">"
			"<polyline points=\"5,15 31,15 31,23 5,23\" stroke=\"black\" stroke-width=\"0\" fill=\"black\" />"
			"<polyline points=\"16,8 0,19 16,30\" stroke=\"black\" stroke-width=\"0\" fill=\"black\" class=\"orientation_left\" />"
			"<polyline points=\"20,8 36,19 20,30\" stroke=\"black\" stroke-width=\"0\" fill=\"black\" class=\"orientation_right\" />"
			"</svg>", id, locoConfig.GetOrientation(), buttonArguments).AddClass("button_orientation"));

		id = "locofunction_" + to_string(locoBaseID);
		std::vector<DataModel::LocoFunctionEntry> functions = locoConfig.GetFunctionStates();
		for (DataModel::LocoFunctionEntry& function : functions)
		{
			string nrText(to_string(function.nr));
			buttonArguments["function"] = nrText;
			switch(function.type)
			{
				case DataModel::LocoFunctionTypeMoment:
					container.AddChildTag(HtmlTagButtonCommandPressRelease(DataModel::LocoFunctions::GetLocoFunctionIcon(function.nr, function.icon), id + "_" + nrText, buttonArguments));
					break;

				default:
					container.AddChildTag(HtmlTagButtonCommandToggle(DataModel::LocoFunctions::GetLocoFunctionIcon(function.nr, function.icon), id + "_" + nrText, function.state, buttonArguments));
					break;
			}
		}
		buttonArguments.erase("function");
		container.AddChildTag(HtmlTagInputHidden("loco", to_string(locoBaseID)).AddId("loco"));
		client.ReplyHtmlWithHeader(container);
	}
}} // namespace Server::Web

