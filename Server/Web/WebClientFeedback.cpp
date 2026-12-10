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
#include <sys/time.h>

#include "DataModel/DataModel.h"
#include "DataModel/AccessoryConfig.h"
#include "DataModel/FeedbackConfig.h"
#include "Server/Web/HtmlTagAccessory.h"
#include "Server/Web/HtmlTagButton.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonCommandWide.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagFeedback.h"
#include "Server/Web/HtmlTagInputCheckbox.h"
#include "Server/Web/HtmlTagInputCheckboxWithLabel.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputIntegerWithLabel.h"
#include "Server/Web/HtmlTagInputText.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/HtmlTagLabel.h"
#include "Server/Web/HtmlTagSelect.h"
#include "Server/Web/HtmlTagSelectWithLabel.h"
#include "Server/Web/HtmlTagSwitch.h"
#include "Server/Web/WebClientStatic.h"
#include "Utils/Integer.h"
#include "Utils/Utils.h"
#include "Version.h"
#include "Server/Web/WebClientFeedback.h"

using namespace DataModel;
using LayoutPosition = DataModel::LayoutItem::LayoutPosition;
using LayoutRotation = DataModel::LayoutItem::LayoutRotation;
using Visible = DataModel::LayoutItem::Visible;
using std::map;
using std::string;
using std::to_string;

namespace Server { namespace Web
{
	void WebClientFeedback::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("feedbackedit", [this](const Arguments& arguments) { HandleFeedbackEdit(arguments); });
		commands.Add("feedbacksave", [this](const Arguments& arguments) { HandleFeedbackSave(arguments); });
		commands.Add("feedbackstate", [this](const Arguments& arguments) { HandleFeedbackState(arguments); });
		commands.Add("feedbacklist", [this](const Arguments&) { HandleFeedbackList(); });
		commands.Add("feedbackaskdelete", [this](const Arguments& arguments) { HandleFeedbackAskDelete(arguments); });
		commands.Add("feedbackdelete", [this](const Arguments& arguments) { HandleFeedbackDelete(arguments); });
		commands.Add("feedbackget", [this](const Arguments& arguments) { HandleFeedbackGet(arguments); });
		commands.Add("devicebus", [this](const Arguments& arguments) { HandleFeedbackDeviceBus(arguments); });
		commands.Add("feedbackadd", [this](const Arguments& arguments) { HandleFeedbackAdd(arguments); });
	}

	void WebClientFeedback::HandleFeedbackEdit(const map<string, string>& arguments)
	{
		HtmlTag content;
		FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);
		string name = Languages::GetText(Languages::TextNew);
		ControlID controlId = Utils::Utils::GetIntegerMapEntry(arguments, "controlid", manager.GetPossibleControlForFeedback());
		string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
		FeedbackPin pin = Utils::Utils::GetIntegerMapEntry(arguments, "pin", FeedbackPinNone);
		FeedbackDevice device = static_cast<FeedbackDevice>(Utils::Utils::GetIntegerMapEntry(arguments, "device", FeedbackDeviceNone));
		FeedbackBus bus = static_cast<FeedbackBus>(Utils::Utils::GetIntegerMapEntry(arguments, "bus", FeedbackBusNone));
		DataModel::FeedbackType feedbackType = static_cast<DataModel::FeedbackType>(Utils::Utils::GetIntegerMapEntry(arguments, "feedbacktype", FeedbackTypeDefault));
		RouteID routeId = Utils::Utils::GetIntegerMapEntry(arguments, "route", RouteNone);
		LayoutPosition posx = Utils::Utils::GetIntegerMapEntry(arguments, "posx", 0);
		LayoutPosition posy = Utils::Utils::GetIntegerMapEntry(arguments, "posy", 0);
		LayoutPosition posz = Utils::Utils::GetIntegerMapEntry(arguments, "posz", LayerUndeletable);
		LayoutRotation rotation = Utils::Utils::GetIntegerMapEntry(arguments, "rotation", DataModel::LayoutItem::Rotation90);
		DataModel::LayoutItem::Visible visible = static_cast<Visible>(Utils::Utils::GetBoolMapEntry(arguments, "visible", feedbackID == FeedbackNone && ((posx || posy) && posz >= LayerUndeletable) ? DataModel::LayoutItem::VisibleYes : DataModel::LayoutItem::VisibleNo));
		if (posz < LayerUndeletable)
		{
			if (controlId == ControlNone)
			{
				controlId = -posz;
			}
			if (pin == FeedbackPinNone)
			{
				pin = posy * 16 + posx + (posx > 8 ? 0 : 1);
			}
		}
		bool inverted = false;
		if (feedbackID > FeedbackNone)
		{
			// existing feedback
			const DataModel::Feedback* feedback = manager.GetFeedback(feedbackID);
			if (feedback)
			{
				name = feedback->GetName();
				matchKey = feedback->GetMatchKey();
				controlId = feedback->GetControlID();
				pin = feedback->GetPin();
				device = feedback->GetDevice();
				bus = feedback->GetBus();
				inverted = feedback->GetInverted();
				feedbackType = feedback->GetFeedbackType();
				routeId = feedback->GetRouteId();
				visible = feedback->GetVisible();
				posx = feedback->GetPosX();
				posy = feedback->GetPosY();
				posz = feedback->GetPosZ();
				rotation = feedback->GetRotation();
			}
		}
		else if (controlId > ControlNone)
		{
			// feedback from hardware database
			const DataModel::FeedbackConfig feedback = manager.GetFeedbackOfConfigByMatchKey(controlId, matchKey);
			if (feedback.GetControlId() == controlId && feedback.GetMatchKey() == matchKey)
			{
				name = feedback.GetName();
				pin = feedback.GetPin();
				device = feedback.GetDevice();
				bus = feedback.GetBus();
			}
		}
		// else new feedback
		if (pin == FeedbackPinNone)
		{
			pin = FeedbackPinMin;
		}

		content.AddChildTag(HtmlTag("h1").AddContent(name).AddId("popup_title"));

		HtmlTag tabMenu("div");
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("main", Languages::TextBasic, true));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("position", Languages::TextPosition));
		content.AddChildTag(tabMenu);

		HtmlTag formContent("form");
		formContent.AddId("editform");
		formContent.AddChildTag(HtmlTagInputHidden("cmd", "feedbacksave"));
		formContent.AddChildTag(HtmlTagInputHidden("feedback", to_string(feedbackID)));

		std::map<DataModel::FeedbackType, Languages::TextSelector> typeOptions;
		typeOptions[DataModel::FeedbackTypeDefault] = Languages::TextDefault;
		typeOptions[DataModel::FeedbackTypeStraight] = Languages::TextStraight;
		typeOptions[DataModel::FeedbackTypeTurn] = Languages::TextTurn;

		const std::map<string, Route*> routes = manager.RouteListByName();
		map<string, RouteID> routeOptions;
		routeOptions["-"] = RouteNone;
		for (auto& track : routes)
		{
			routeOptions[track.first] = track.second->GetID();
		}

		HtmlTag mainContent("div");
		mainContent.AddId("tab_main");
		mainContent.AddClass("tab_content");
		mainContent.AddChildTag(HtmlTagInputTextWithLabel("name", Languages::TextName, name).AddAttribute("onkeyup", "updateName();"));
		mainContent.AddChildTag(html.HtmlTagControlFeedback(controlId));
		mainContent.AddChildTag(html.HtmlTagMatchKeyFeedback(controlId, matchKey));
		mainContent.AddChildTag(HtmlTag("div").AddId("select_device_bus").AddChildTag(html.HtmlTagFeedbackDeviceBus(controlId, device, bus)));
		string modulePin(" ");
		modulePin += Languages::GetText(Languages::TextModule);
		modulePin += string(":");
		modulePin += HtmlTag("span").AddId("calc_module").AddContent(to_string(((pin - 1) >> 4) + 1));
		modulePin += string(" ");
		modulePin += Languages::GetText(Languages::TextPin);
		modulePin += string(":");
		modulePin += HtmlTag("span").AddId("calc_pin").AddContent(to_string(((pin - 1) & 0x0F) + 1));
		mainContent.AddChildTag(HtmlTagInputIntegerWithLabel("pin", Languages::TextPin, pin, FeedbackPinMin, FeedbackPinMax).AddContent(modulePin));
		mainContent.AddChildTag(HtmlTagInputCheckboxWithLabel("inverted", Languages::TextInverted, "true", inverted));
		mainContent.AddChildTag(HtmlTagSelectWithLabel("feedbacktype", Languages::TextType, typeOptions, feedbackType));
		mainContent.AddChildTag(HtmlTagSelectWithLabel("route", Languages::TextExecuteRoute, routeOptions, routeId));
		formContent.AddChildTag(mainContent);

		formContent.AddChildTag(html.HtmlTagTabPosition(posx, posy, posz, rotation, visible));

		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(formContent));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientFeedback::HandleFeedbackSave(const map<string, string>& arguments)
	{
		const FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);
		const string name = Utils::Utils::GetStringMapEntry(arguments, "name");
		const ControlID controlId = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		const string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
		const FeedbackPin pin = static_cast<FeedbackPin>(Utils::Utils::GetIntegerMapEntry(arguments, "pin", 1));
		const FeedbackDevice device = static_cast<FeedbackDevice>(Utils::Utils::GetIntegerMapEntry(arguments, "device", FeedbackDeviceNone));
		const FeedbackBus bus = static_cast<FeedbackBus>(Utils::Utils::GetIntegerMapEntry(arguments, "bus", FeedbackBusNone));
		const bool inverted = Utils::Utils::GetBoolMapEntry(arguments, "inverted");
		const DataModel::FeedbackType feedbackType = static_cast<DataModel::FeedbackType>(Utils::Utils::GetIntegerMapEntry(arguments, "feedbacktype", FeedbackTypeDefault));
		const RouteID routeId = Utils::Utils::GetIntegerMapEntry(arguments, "route", RouteNone);
		const DataModel::LayoutItem::Visible visible = static_cast<Visible>(Utils::Utils::GetBoolMapEntry(arguments, "visible", DataModel::LayoutItem::VisibleNo));
		const LayoutPosition posX = Utils::Utils::GetIntegerMapEntry(arguments, "posx", 0);
		const LayoutPosition posY = Utils::Utils::GetIntegerMapEntry(arguments, "posy", 0);
		const LayoutPosition posZ = Utils::Utils::GetIntegerMapEntry(arguments, "posz", 0);
		const LayoutRotation rotation = Utils::Utils::GetIntegerMapEntry(arguments, "rotation", DataModel::LayoutItem::Rotation90);
		string result;
		if (!manager.FeedbackSave(feedbackID,
			name,
			visible,
			posX,
			posY,
			posZ,
			rotation,
			controlId,
			matchKey,
			pin,
			device,
			bus,
			inverted,
			feedbackType,
			routeId,
			result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextFeedbackSaved, name);
	}

	void WebClientFeedback::HandleFeedbackState(const map<string, string>& arguments)
	{
		FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);
		DataModel::Feedback::FeedbackState state = (Utils::Utils::GetStringMapEntry(arguments, "state", "occupied").compare("occupied") == 0 ? DataModel::Feedback::FeedbackStateOccupied : DataModel::Feedback::FeedbackStateFree);

		manager.FeedbackState(feedbackID, state);

		client.ReplyHtmlWithHeaderAndParagraph(state ? Languages::TextFeedbackStateIsOn : Languages::TextFeedbackStateIsOff, manager.GetFeedbackName(feedbackID));
	}

	void WebClientFeedback::HandleFeedbackList()
	{
		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextFeedbacks));
		HtmlTag table("table");
		const map<string,DataModel::FeedbackConfig> feedbackList = manager.FeedbackConfigByName();
		map<string,string> feedbackArgument;
		for (auto& feedback : feedbackList)
		{
			const DataModel::FeedbackConfig& feedbackConfig = feedback.second;
			HtmlTag row("tr");
			row.AddChildTag(HtmlTag("td").AddContent(feedback.first));
			const FeedbackID feedbackId = feedbackConfig.GetFeedbackId();
			const string& feedbackIdString = to_string(feedbackId);
			feedbackArgument["feedback"] = feedbackIdString;
			if (feedbackId == FeedbackNone)
			{
				feedbackArgument["control"] = to_string(feedbackConfig.GetControlId());
				feedbackArgument["matchkey"] = feedbackConfig.GetMatchKey();
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextImport, "feedbackedit_" + feedbackIdString, feedbackArgument, "feedbacklist")));
			}
			else
			{
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextEdit, "feedbackedit_" + feedbackIdString, feedbackArgument, "feedbacklist")));
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextDelete, "feedbackaskdelete_" + feedbackIdString, feedbackArgument)));
			}
			table.AddChildTag(row);
		}
		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(table));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonPopupWide(Languages::TextNew, "feedbackedit_0", "feedbacklist"));
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientFeedback::HandleFeedbackAskDelete(const map<string, string>& arguments)
	{
		FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);

		if (feedbackID == FeedbackNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextFeedbackDoesNotExist);
			return;
		}

		const DataModel::Feedback* feedback = manager.GetFeedback(feedbackID);
		if (feedback == nullptr)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextFeedbackDoesNotExist);
			return;
		}

		HtmlTag content;
		const string& feedbackName = feedback->GetName();
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextDeleteFeedback));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToDelete, feedbackName));
		content.AddContent(HtmlTag("form").AddId("editform")
			.AddContent(HtmlTagInputHidden("cmd", "feedbackdelete"))
			.AddContent(HtmlTagInputHidden("feedback", to_string(feedbackID))
			));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientFeedback::HandleFeedbackDelete(const map<string, string>& arguments)
	{
		FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);
		const DataModel::Feedback* feedback = manager.GetFeedback(feedbackID);
		if (feedback == nullptr)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextFeedbackDoesNotExist);
			return;
		}

		string name = feedback->GetName();
		string result;
		if (!manager.FeedbackDelete(feedbackID, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextFeedbackDeleted, name);
	}

	void WebClientFeedback::HandleFeedbackGet(const map<string, string>& arguments)
	{
		FeedbackID feedbackID = Utils::Utils::GetIntegerMapEntry(arguments, "feedback", FeedbackNone);
		const DataModel::Feedback* feedback = manager.GetFeedback(feedbackID);
		if (!feedback)
		{
			client.ReplyHtmlWithHeader(HtmlTag());
			return;
		}

		const LayerID layer = Utils::Utils::GetIntegerMapEntry(arguments, "layer", LayerNone);
		if (feedback->CheckControl(layer))
		{
			client.ReplyHtmlWithHeader(HtmlTagFeedback(feedback, true));
			return;
		}

		if (layer < LayerNone || feedback->GetVisible() == DataModel::LayoutItem::VisibleNo)
		{
			client.ReplyHtmlWithHeader(HtmlTag());
			return;
		}

		client.ReplyHtmlWithHeader(HtmlTagFeedback(feedback));
	}

	void WebClientFeedback::HandleFeedbackDeviceBus(const map<string, string>& arguments)
	{
		const ControlID controlID = static_cast<ControlID>(Utils::Utils::GetIntegerMapEntry(arguments, "control"));
		const FeedbackDevice device = static_cast<FeedbackDevice>(Utils::Utils::GetIntegerMapEntry(arguments, "device", FeedbackDeviceNone));
		const FeedbackBus bus = static_cast<FeedbackBus>(Utils::Utils::GetIntegerMapEntry(arguments, "bus", FeedbackBusNone));
		client.ReplyHtmlWithHeader(html.HtmlTagFeedbackDeviceBus(controlID, device, bus));
	}

	void WebClientFeedback::HandleFeedbackAdd(const map<string, string>& arguments)
	{
		const unsigned int counter = Utils::Utils::GetIntegerMapEntry(arguments, "counter", 1);
		const TrackID trackID = Utils::Utils::GetIntegerMapEntry(arguments, "track", TrackNone);
		client.ReplyHtmlWithHeader(html.HtmlTagSelectFeedbackForTrack(counter, trackID));
	}
}} // namespace Server::Web

