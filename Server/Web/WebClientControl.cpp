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

#include <map>
#include <string>

#include "DataModel/DataModel.h"
#include "DataModel/LocoConfig.h"
#include "Hardware/HardwareHandler.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/HtmlTagSelectWithLabel.h"
#include "Server/Web/WebClientControl.h"
#include "Server/Web/WebClientStatic.h"
#include "Utils/Utils.h"

using namespace DataModel;
using std::map;
using std::string;
using std::to_string;

namespace Server { namespace Web
{
	void WebClientControl::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("controledit", [this](const Arguments& arguments) { HandleControlEdit(arguments); });
		commands.Add("controlsave", [this](const Arguments& arguments) { HandleControlSave(arguments); });
		commands.Add("controllist", [this](const Arguments&) { HandleControlList(); });
		commands.Add("controlaskdelete", [this](const Arguments& arguments) { HandleControlAskDelete(arguments); });
		commands.Add("controldelete", [this](const Arguments& arguments) { HandleControlDelete(arguments); });
		commands.Add("controlarguments", [this](const Arguments& arguments) { HandleControlArguments(arguments); });
		commands.Add("protocol", [this](const Arguments& arguments) { HandleProtocol(arguments); });
	}

	void WebClientControl::HandleControlEdit(const map<string, string>& arguments)
	{
		HtmlTag content;
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		HardwareType hardwareType = HardwareTypeNone;
		string name = Languages::GetText(Languages::TextNew);
		string arg1;
		string arg2;
		string arg3;
		string arg4;
		string arg5;

		if (controlID != ControlIdNone)
		{
			Hardware::HardwareParams* params = manager.GetHardware(controlID);
			if (params != nullptr)
			{
				hardwareType = params->GetHardwareType();
				name = params->GetName();
				arg1 = params->GetArg1();
				arg2 = params->GetArg2();
				arg3 = params->GetArg3();
				arg4 = params->GetArg4();
				arg5 = params->GetArg5();
			}
		}

		const std::map<string,HardwareType> hardwareOptions = WebClientStatic::ListHardwareNames();

		content.AddChildTag(HtmlTag("h1").AddContent(name).AddId("popup_title"));
		HtmlTag form("form");
		form.AddId("editform");
		form.AddChildTag(HtmlTagInputHidden("cmd", "controlsave"));
		form.AddChildTag(HtmlTagInputHidden("control", to_string(controlID)));
		form.AddChildTag(HtmlTagInputTextWithLabel("name", Languages::TextName, name).AddAttribute("onkeyup", "updateName();"));

		HtmlTagSelectWithLabel selectHardwareType("hardwaretype", Languages::TextType, hardwareOptions, hardwareType);
		selectHardwareType.AddAttribute("onchange", "getArgumentsOfHardwareType();");
		form.AddChildTag(selectHardwareType);

		HtmlTag controlArguments("div");
		controlArguments.AddId("controlarguments");
		controlArguments.AddChildTag(WebClientStatic::HtmlTagControlArguments(hardwareType, arg1, arg2, arg3, arg4, arg5));
		form.AddChildTag(controlArguments);

		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(form));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientControl::HandleControlSave(const map<string, string>& arguments)
	{
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		string name = Utils::Utils::GetStringMapEntry(arguments, "name");
		HardwareType hardwareType = static_cast<HardwareType>(Utils::Utils::GetIntegerMapEntry(arguments, "hardwaretype", HardwareTypeNone));
		string arg1 = Utils::Utils::GetStringMapEntry(arguments, "arg1");
		string arg2 = Utils::Utils::GetStringMapEntry(arguments, "arg2");
		string arg3 = Utils::Utils::GetStringMapEntry(arguments, "arg3");
		string arg4 = Utils::Utils::GetStringMapEntry(arguments, "arg4");
		string arg5 = Utils::Utils::GetStringMapEntry(arguments, "arg5");
		string result;

		if (!manager.ControlSave(controlID, hardwareType, name, arg1, arg2, arg3, arg4, arg5, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextControlSaved, name);
	}

	void WebClientControl::HandleControlAskDelete(const map<string, string>& arguments)
	{
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlNone);

		if (controlID == ControlNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextControlDoesNotExist);
			return;
		}

		const Hardware::HardwareParams* control = manager.GetHardware(controlID);
		if (control == nullptr)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextControlDoesNotExist);
			return;
		}

		HtmlTag content;
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextDeleteControl));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToDelete, control->GetName()));
		content.AddContent(HtmlTag("form").AddId("editform")
			.AddContent(HtmlTagInputHidden("cmd", "controldelete"))
			.AddContent(HtmlTagInputHidden("control", to_string(controlID))
			));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientControl::HandleControlDelete(const map<string, string>& arguments)
	{
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlNone);
		const Hardware::HardwareParams* control = manager.GetHardware(controlID);
		if (control == nullptr)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextControlDoesNotExist);
			return;
		}

		string name = control->GetName();

		if (!manager.ControlDelete(controlID))
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextControlDoesNotExist);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextControlDeleted, name);
	}

	void WebClientControl::HandleControlList()
	{
		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextControls));
		HtmlTag table("table");
		const map<string,Hardware::HardwareParams*> hardwareList = manager.ControlListByName();
		map<string,string> hardwareArgument;
		for (const std::pair<const string,Hardware::HardwareParams*>& hardware : hardwareList)
		{
			HtmlTag row("tr");
			row.AddChildTag(HtmlTag("td").AddContent(hardware.first));
			string controlIdString = to_string(hardware.second->GetControlID());
			hardwareArgument["control"] = controlIdString;
			row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextEdit, "controledit_" + controlIdString, hardwareArgument, "controllist")));
			row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextDelete, "controlaskdelete_" + controlIdString, hardwareArgument)));
			table.AddChildTag(row);
		}
		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(table));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonPopupWide(Languages::TextNew, "controledit_0", "controllist"));
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientControl::HandleControlArguments(const map<string, string>& arguments)
	{
		HardwareType hardwareType = static_cast<HardwareType>(Utils::Utils::GetIntegerMapEntry(arguments, "hardwaretype"));
		client.ReplyHtmlWithHeader(WebClientStatic::HtmlTagControlArguments(hardwareType));
	}

	void WebClientControl::HandleProtocol(const map<string, string>& arguments)
	{
		const ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		if (controlID == ControlIdNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextControlDoesNotExist);
			return;
		}

		// the currently selected matchkey is sent by the client so it does not get lost when the control is changed
		const bool hasMatchKey = (arguments.count("matchkey") > 0);
		const string matchKeyArgument = Utils::Utils::GetStringMapEntry(arguments, "matchkey");

		if (arguments.count("loco") > 0)
		{
			const LocoID locoID = Utils::Utils::GetIntegerMapEntry(arguments, "loco", LocoNone);
			string matchKey = matchKeyArgument;
			Protocol protocol = ProtocolNone;
			if (locoID != LocoNone)
			{
				// existing loco
				const LocoConfig loco = manager.GetLoco(locoID);
				protocol = loco.GetProtocol();
				if (!hasMatchKey)
				{
					matchKey = loco.GetMatchKey();
				}
			}
			else if (matchKey.size() > 0)
			{
				// loco from hardware database
				const LocoConfig loco = manager.GetLocoOfConfigByMatchKey(controlID, matchKey);
				if ((loco.GetControlID() == controlID) && (loco.GetMatchKey() == matchKey))
				{
					protocol = loco.GetProtocol();
				}
			}
			client.ReplyHtmlWithHeader(html.HtmlTagMatchKeyProtocolLoco(controlID, matchKey, protocol));
			return;
		}

		string existingMatchKey;
		Protocol existingProtocol = ProtocolNone;
		bool existingObject = false;

		const AccessoryID accessoryID = Utils::Utils::GetIntegerMapEntry(arguments, "accessory", AccessoryNone);
		const SwitchID switchID = Utils::Utils::GetIntegerMapEntry(arguments, "switch", SwitchNone);
		const SignalID signalID = Utils::Utils::GetIntegerMapEntry(arguments, "signal", SignalNone);
		if (accessoryID != AccessoryNone)
		{
			const Accessory* accessory = manager.GetAccessory(accessoryID);
			if (accessory)
			{
				existingObject = true;
				existingMatchKey = accessory->GetMatchKey();
				existingProtocol = accessory->GetProtocol();
			}
		}
		else if (switchID != SwitchNone)
		{
			const Switch* mySwitch = manager.GetSwitch(switchID);
			if (mySwitch)
			{
				existingObject = true;
				existingMatchKey = mySwitch->GetMatchKey();
				existingProtocol = mySwitch->GetProtocol();
			}
		}
		else if (signalID != SignalNone)
		{
			const Signal* signal = manager.GetSignal(signalID);
			if (signal)
			{
				existingObject = true;
				existingMatchKey = signal->GetMatchKey();
				existingProtocol = signal->GetProtocol();
			}
		}

		string matchKey = matchKeyArgument;
		Protocol protocol = existingProtocol;
		if (existingObject)
		{
			if (!hasMatchKey)
			{
				matchKey = existingMatchKey;
			}
		}
		else if (matchKey.size() > 0)
		{
			// accessory, switch or signal from hardware database
			const AccessoryConfig accessoryConfig = manager.GetAccessoryOfConfigByMatchKey(controlID, matchKey);
			if ((accessoryConfig.GetControlId() == controlID) && (accessoryConfig.GetMatchKey() == matchKey))
			{
				protocol = accessoryConfig.GetProtocol();
			}
		}
		client.ReplyHtmlWithHeader(html.HtmlTagMatchKeyProtocolAccessory(controlID, matchKey, protocol));
	}
}} // namespace Server::Web

