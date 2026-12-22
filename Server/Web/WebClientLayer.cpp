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

#include <climits>
#include <deque>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include "DataModel/DataModel.h"
#include "DataModel/Layer.h"
#include "DataModel/ObjectIdentifier.h"
#include "Server/Web/HtmlTagAccessory.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagCounter.h"
#include "Server/Web/HtmlTagFeedback.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/HtmlTagRoute.h"
#include "Server/Web/HtmlTagSignal.h"
#include "Server/Web/HtmlTagSwitch.h"
#include "Server/Web/HtmlTagText.h"
#include "Server/Web/HtmlTagTrack.h"
#include "Server/Web/WebClientLayer.h"
#include "Utils/Utils.h"

using namespace DataModel;
using LayoutPosition = DataModel::LayoutItem::LayoutPosition;
using std::map;
using std::string;
using std::to_string;

namespace Server { namespace Web
{
	void WebClientLayer::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("layeredit", [this](const Arguments& arguments) { HandleLayerEdit(arguments); });
		commands.Add("layersave", [this](const Arguments& arguments) { HandleLayerSave(arguments); });
		commands.Add("layerlist", [this](const Arguments&) { HandleLayerList(); });
		commands.Add("layeraskdelete", [this](const Arguments& arguments) { HandleLayerAskDelete(arguments); });
		commands.Add("layerdelete", [this](const Arguments& arguments) { HandleLayerDelete(arguments); });
		commands.Add("layerselector", [this](const Arguments& arguments) { HandleLayerSelector(arguments); });
		commands.Add("layout", [this](const Arguments& arguments) { HandleLayout(arguments); });
		commands.Add("movegroup", [this](const Arguments& arguments) { HandleMoveGroup(arguments); });
		commands.Add("rotate", [this](const Arguments& arguments) { HandleRotate(arguments); });
	}

	void WebClientLayer::HandleLayerEdit(const map<string, string>& arguments)
	{
		HtmlTag content;
		LayerID layerID = Utils::Utils::GetIntegerMapEntry(arguments, "layer", LayerNone);
		string name = Languages::GetText(Languages::TextNew);

		if (layerID != LayerNone)
		{
			Layer* layer = manager.GetLayer(layerID);
			if (layer != nullptr)
			{
				name = layer->GetName();
			}
		}

		content.AddChildTag(HtmlTag("h1").AddContent(name).AddId("popup_title"));
		HtmlTag form("form");
		form.AddId("editform");
		form.AddChildTag(HtmlTagInputHidden("cmd", "layersave"));
		form.AddChildTag(HtmlTagInputHidden("layer", to_string(layerID)));
		form.AddChildTag(HtmlTagInputTextWithLabel("name", Languages::TextName, name).AddAttribute("onkeyup", "updateName();"));
		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(form));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLayer::HandleLayerSave(const map<string, string>& arguments)
	{
		LayerID layerID = Utils::Utils::GetIntegerMapEntry(arguments, "layer", LayerNone);
		string name = Utils::Utils::GetStringMapEntry(arguments, "name");
		string result;

		if (!manager.LayerSave(layerID, name, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextLayerSaved, name);
	}

	void WebClientLayer::HandleLayerAskDelete(const map<string, string>& arguments)
	{
		LayerID layerID = Utils::Utils::GetIntegerMapEntry(arguments, "layer", LayerNone);

		if (layerID == LayerNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLayerDoesNotExist);
			return;
		}

		if (layerID == LayerUndeletable)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextLayer1IsUndeletable);
			return;
		}

		const Layer* layer = manager.GetLayer(layerID);
		if (layer == nullptr)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::GetText(Languages::TextLayerDoesNotExist));
			return;
		}

		HtmlTag content;
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextDeleteLayer));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToDelete, layer->GetName()));
		content.AddContent(HtmlTag("form").AddId("editform")
			.AddContent(HtmlTagInputHidden("cmd", "layerdelete"))
			.AddContent(HtmlTagInputHidden("layer", to_string(layerID))
			));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLayer::HandleLayerDelete(const map<string, string>& arguments)
	{
		LayerID layerID = Utils::Utils::GetIntegerMapEntry(arguments, "layer", LayerNone);

		if (layerID == LayerNone)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextLayerDoesNotExist);
			return;
		}

		if (layerID == LayerUndeletable)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextLayer1IsUndeletable);
			return;
		}

		const Layer* layer = manager.GetLayer(layerID);
		if (layer == nullptr)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextLayerDoesNotExist);
			return;
		}

		string name = layer->GetName();
		string result;
		if (!manager.LayerDelete(layerID, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextLayerDeleted, name);
	}

	void WebClientLayer::HandleLayerList()
	{
		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextLayers));
		HtmlTag table("table");
		const map<string,LayerID> layerList = manager.LayerListByName();
		map<string,string> layerArgument;
		for (const std::pair<const string,LayerID>& layer : layerList)
		{
			HtmlTag row("tr");
			row.AddChildTag(HtmlTag("td").AddContent(layer.first));
			string layerIdString = to_string(layer.second);
			layerArgument["layer"] = layerIdString;
			row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextEdit, "layeredit_" + layerIdString, layerArgument, "layerlist")));
			if (layer.second != LayerUndeletable)
			{
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextDelete, "layeraskdelete_" + layerIdString, layerArgument)));
			}
			table.AddChildTag(row);
		}
		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(table));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonPopupWide(Languages::TextNew, "layeredit_0", "layerlist"));
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLayer::HandleLayerSelector(const map<string,string>& arguments)
	{
		const LayerID layerID = Utils::Utils::GetIntegerMapEntry(arguments, "layer");
		client.ReplyHtmlWithHeader(html.HtmlTagLayerSelector(layerID));
	}

	void WebClientLayer::HandleLayout(const map<string, string>& arguments)
	{
		const LayerID layer = static_cast<LayerID>(Utils::Utils::GetIntegerMapEntry(arguments, "layer", INT_MIN));
		HtmlTag content;

		if (layer < LayerUndeletable)
		{
			const map<FeedbackID,Feedback*>& feedbacks = manager.FeedbackList();
			for (const std::pair<const FeedbackID,Feedback*>& f : feedbacks)
			{
				const Feedback* feedback = f.second;
				if (!feedback->CheckControl(layer))
				{
					continue;
				}
				content.AddChildTag(HtmlTagFeedback(feedback, true));
			}
			client.ReplyHtmlWithHeader(content);
			return;
		}

		const map<TextID,DataModel::Text*>& texts = manager.TextList();
		for (const std::pair<const TextID,DataModel::Text*>& text : texts)
		{
			if (!text.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagText(text.second));
		}

		const map<TrackID,DataModel::Track*>& tracks = manager.TrackList();
		for (const std::pair<const TrackID,DataModel::Track*>& track : tracks)
		{
			if (!track.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagTrack(manager, track.second));
		}

		const map<SignalID,DataModel::Signal*>& signals = manager.SignalList();
		for (const std::pair<const SignalID,DataModel::Signal*>& signal : signals)
		{
			if (!signal.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagSignal(manager, signal.second));
		}

		const map<AccessoryID,DataModel::Accessory*>& accessories = manager.AccessoryList();
		for (const std::pair<const AccessoryID,DataModel::Accessory*>& accessory : accessories)
		{
			if (!accessory.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagAccessory(accessory.second));
		}

		const map<SwitchID,DataModel::Switch*>& switches = manager.SwitchList();
		for (const std::pair<const SwitchID,DataModel::Switch*>& mySwitch : switches)
		{
			if (!mySwitch.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagSwitch(mySwitch.second));
		}

		const map<FeedbackID,Feedback*>& feedbacks = manager.FeedbackList();
		for (const std::pair<const FeedbackID,Feedback*>& feedback : feedbacks)
		{
			if (!feedback.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagFeedback(feedback.second));
		}

		const map<RouteID,DataModel::Route*>& routes = manager.RouteList();
		for (const std::pair<const RouteID,DataModel::Route*>& route : routes)
		{
			if (!route.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagRoute(route.second));
		}

		const map<CounterID,DataModel::Counter*>& counters = manager.CounterList();
		for (const std::pair<const CounterID,DataModel::Counter*>& counter : counters)
		{
			if (!counter.second->IsVisibleOnLayer(layer))
			{
				continue;
			}
			content.AddChildTag(HtmlTagCounter(counter.second));
		}

		client.ReplyHtmlWithHeader(content);
	}

	void WebClientLayer::HandleMoveGroup(const map<string, string>& arguments)
	{
		// expected arguments: ids=track3,switch5,... dx=<int> dy=<int>
		const int deltaX = Utils::Utils::GetIntegerMapEntry(arguments, "dx", 0);
		const int deltaY = Utils::Utils::GetIntegerMapEntry(arguments, "dy", 0);
		const int maxDelta = static_cast<int>(std::numeric_limits<LayoutPosition>::max());
		if ((deltaX < -maxDelta) || (deltaX > maxDelta) || (deltaY < -maxDelta) || (deltaY > maxDelta))
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextUnableToCalculatePosition);
			return;
		}

		std::deque<string> idStrings;
		Utils::Utils::SplitString(Utils::Utils::GetStringMapEntry(arguments, "ids"), ",", idStrings);
		std::vector<ObjectIdentifier> identifiers;
		for (const string& idString : idStrings)
		{
			if (idString.empty())
			{
				continue;
			}
			identifiers.push_back(ObjectIdentifier(idString));
		}

		string result;
		if (!manager.LayoutItemsMove(identifiers, static_cast<LayoutPosition>(deltaX), static_cast<LayoutPosition>(deltaY), result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}
		client.ReplyResponse(WebClientReply::ResponseInfo, result);
	}

	void WebClientLayer::HandleRotate(const map<string, string>& arguments)
	{
		string result;
		manager.LayoutItemRotate(ObjectIdentifier(arguments), result);
		client.ReplyHtmlWithHeaderAndParagraph(result);
	}
}} // namespace Server::Web

