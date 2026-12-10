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
#include <vector>

#include "DataModel/DataModel.h"
#include "DataModel/LocoConfig.h"
#include "Server/Web/HtmlTagButtonCancel.h"
#include "Server/Web/HtmlTagButtonCommandWide.h"
#include "Server/Web/HtmlTagButtonOK.h"
#include "Server/Web/HtmlTagButtonPopupWide.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputIntegerWithLabel.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/WebClientMultipleUnit.h"
#include "Server/Web/WebClientStatic.h"
#include "Utils/Utils.h"

using namespace DataModel;
using std::map;
using std::string;
using std::to_string;
using std::vector;

namespace Server { namespace Web
{
	void WebClientMultipleUnit::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("multipleunitedit", [this](const Arguments& arguments) { HandleMultipleUnitEdit(arguments); });
		commands.Add("multipleunitsave", [this](const Arguments& arguments) { HandleMultipleUnitSave(arguments); });
		commands.Add("multipleunitlist", [this](const Arguments&) { HandleMultipleUnitList(); });
		commands.Add("multipleunitaskdelete", [this](const Arguments& arguments) { HandleMultipleUnitAskDelete(arguments); });
		commands.Add("multipleunitdelete", [this](const Arguments& arguments) { HandleMultipleUnitDelete(arguments); });
		commands.Add("multipleunitrelease", [this](const Arguments& arguments) { HandleMultipleUnitRelease(arguments); });
	}

	void WebClientMultipleUnit::HandleMultipleUnitRelease(const map<string, string>& arguments)
	{
		bool ret = false;
		MultipleUnitID multipleUnitID = Utils::Utils::GetIntegerMapEntry(arguments, "multipleunit", MultipleUnitNone);
		if (multipleUnitID != LocoNone)
		{
			ret = manager.MultipleUnitRelease(multipleUnitID);
		}
		else
		{
			TrackID trackID = static_cast<TrackID>(Utils::Utils::GetIntegerMapEntry(arguments, "track", TrackNone));
			ret = manager.LocoBaseReleaseOnTrack(trackID);
		}
		client.ReplyHtmlWithHeaderAndParagraph(ret ? "Loco released" : "Loco not released");
	}

	map<string,ObjectID> WebClientMultipleUnit::GetMultipleUnitSlaveOptions() const
	{
		map<string, ObjectID> options;

		map<string, LocoConfig> allLocos = manager.LocoConfigsByName();
		for (std::pair<const string, LocoConfig>& loco : allLocos)
		{
			options[loco.first] = loco.second.GetLocoID();
		}
		return options;
	}

	void WebClientMultipleUnit::HandleMultipleUnitEdit(const map<string, string>& arguments)
	{
		HtmlTag content;
		const MultipleUnitID multipleUnitID = Utils::Utils::GetIntegerMapEntry(arguments, "multipleunit", MultipleUnitNone);
		ControlID controlID = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlNone);
		string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
		string name = Languages::GetText(Languages::TextNew);
		bool pushpull = false;
		Address serverAddress = AddressNone;
		Length length = 0;
		Speed maxSpeed = MaxSpeed;
		Speed travelSpeed = DefaultTravelSpeed;
		Speed reducedSpeed = DefaultReducedSpeed;
		Speed creepingSpeed = DefaultCreepingSpeed;
		TrainType trainType = TrainTypeOther;
		LocoFunctionEntry locoFunctions[NumberOfLocoFunctions];
		vector<Relation*> slaves;

		if (multipleUnitID != MultipleUnitNone)
		{
			// existing multiple unit
			const LocoConfig multipleUnit = manager.GetMultipleUnit(multipleUnitID);
			if (multipleUnit.GetLocoID() == multipleUnitID)
			{
				controlID = multipleUnit.GetControlID();
				matchKey = multipleUnit.GetMatchKey();
				name = multipleUnit.GetName();
				pushpull = multipleUnit.GetPushpull();
				serverAddress = multipleUnit.GetServerAddress();
				length = multipleUnit.GetLength();
				maxSpeed = multipleUnit.GetMaxSpeed();
				travelSpeed = multipleUnit.GetTravelSpeed();
				reducedSpeed = multipleUnit.GetReducedSpeed();
				creepingSpeed = multipleUnit.GetCreepingSpeed();
				trainType = multipleUnit.GetTrainType();
				multipleUnit.GetFunctionStates(locoFunctions);
				slaves = html.ConvertSlaveIDVectorToRelation(multipleUnitID, multipleUnit.GetSlaves());
			}
		}
		else if (controlID != ControlNone)
		{
			// multiple unit from hardware database
			DataModel::LocoConfig multipleUnit = manager.GetMultipleUnitOfConfigByMatchKey(controlID, matchKey);

			if ((multipleUnit.GetControlID() == controlID) && (multipleUnit.GetMatchKey() == matchKey))
			{
				name = multipleUnit.GetName();
				multipleUnit.GetFunctionStates(locoFunctions);
				slaves = html.ConvertSlaveIDVectorToRelation(multipleUnitID, multipleUnit.GetSlaves());
			}
		}
		// else new multiple unit

		content.AddChildTag(HtmlTag("h1").AddContent(name).AddId("popup_title"));
		HtmlTag tabMenu("div");
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("basic", Languages::TextBasic, true));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("functions", Languages::TextFunctions));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("slaves", Languages::TextMultipleUnit));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("automode", Languages::TextAutomode));
		content.AddChildTag(tabMenu);

		HtmlTag formContent("form");
		formContent.AddId("editform");
		formContent.AddChildTag(HtmlTagInputHidden("cmd", "multipleunitsave"));
		formContent.AddChildTag(HtmlTagInputHidden("multipleunit", to_string(multipleUnitID)));

		HtmlTag basicContent("div");
		basicContent.AddId("tab_basic");
		basicContent.AddClass("tab_content");
		basicContent.AddChildTag(HtmlTagInputTextWithLabel("name", Languages::TextName, name).AddAttribute("onkeyup", "updateName();"));
		basicContent.AddChildTag(html.HtmlTagControlMultipleUnit(controlID, multipleUnitID));
		if (manager.IsServerEnabled())
		{
			basicContent.AddChildTag(HtmlTagInputIntegerWithLabel("serveraddress", Languages::TextServerAddress, serverAddress, 0, 9999));
		}
		basicContent.AddChildTag(HtmlTagInputIntegerWithLabel("length", Languages::TextTrainLength, length, 0, 99999));

		basicContent.AddChildTag(WebClientStatic::HtmlTagSelectTrainType(trainType));
		formContent.AddChildTag(basicContent);

		formContent.AddChildTag(WebClientStatic::HtmlTagTabFunctions(locoFunctions));

		formContent.AddChildTag(html.HtmlTagSelectSlave("slave", slaves, GetMultipleUnitSlaveOptions()));

		formContent.AddChildTag(WebClientStatic::HtmlTagTabAutomode(pushpull, maxSpeed, travelSpeed, reducedSpeed, creepingSpeed));

		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(formContent));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientMultipleUnit::HandleMultipleUnitSave(const map<string, string>& arguments)
	{
		const MultipleUnitID multipleUnitId = Utils::Utils::GetIntegerMapEntry(arguments, "multipleunit", MultipleUnitNone);
		const string name = Utils::Utils::GetStringMapEntry(arguments, "name");
		const ControlID controlId = Utils::Utils::GetIntegerMapEntry(arguments, "control", ControlIdNone);
		const string matchKey = Utils::Utils::GetStringMapEntry(arguments, "matchkey");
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

		vector<LocoID> slaveIDs = WebClientStatic::InterpretSlaveData("slave", arguments);
		vector<Relation*> slaves = html.ConvertSlaveIDVectorToRelation(multipleUnitId, slaveIDs);

		string result;

		if (!manager.MultipleUnitSave(multipleUnitId,
			name,
			controlId,
			matchKey,
			address,
			serverAddress,
			length,
			pushpull,
			maxSpeed,
			travelSpeed,
			reducedSpeed,
			creepingSpeed,
			type,
			locoFunctions,
			slaves,
			result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextMultipleUnitSaved, name);
	}

	void WebClientMultipleUnit::HandleMultipleUnitList()
	{
		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextMultipleUnits));
		HtmlTag table("table");
		const map<string,LocoConfig> multipleUnitList = manager.MultipleUnitConfigByName();
		map<string,string> multipleUnitArgument;
		for (const std::pair<const string,LocoConfig>& multipleUnit : multipleUnitList)
		{
			const LocoConfig& locoConfig = multipleUnit.second;
			HtmlTag row("tr");
			row.AddChildTag(HtmlTag("td").AddContent(multipleUnit.first));
			const MultipleUnitID multipleUnitId = locoConfig.GetLocoID();
			const string& multipleUnitIdString = to_string(multipleUnitId);
			multipleUnitArgument["multipleunit"] = multipleUnitIdString;
			if (multipleUnitId == LocoNone)
			{
				multipleUnitArgument["control"] = to_string(locoConfig.GetControlID());
				multipleUnitArgument["matchkey"] = locoConfig.GetMatchKey();
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextImport, "multipleunitedit_" + multipleUnitIdString, multipleUnitArgument, "multipleunitlist")));
				row.AddChildTag(HtmlTag("td").AddContent("&nbsp;"));
				row.AddChildTag(HtmlTag("td").AddContent("&nbsp;"));
			}
			else
			{
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextEdit, "multipleunitedit_" + multipleUnitIdString, multipleUnitArgument, "multipleunitlist")));
				row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonPopupWide(Languages::TextDelete, "multipleunitaskdelete_" + multipleUnitIdString, multipleUnitArgument)));
				if (multipleUnit.second.IsInUse())
				{
					row.AddChildTag(HtmlTag("td").AddChildTag(HtmlTagButtonCommandWide(Languages::TextRelease, "multipleunitrelease_" + multipleUnitIdString, multipleUnitArgument, "hideElement('b_locorelease_" + multipleUnitIdString + "');")));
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
		content.AddChildTag(HtmlTagButtonPopupWide(Languages::TextNew, "multipleunitedit_0", "multipleunitlist"));
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientMultipleUnit::HandleMultipleUnitAskDelete(const map<string, string>& arguments)
	{
		MultipleUnitID multipleUnitID = Utils::Utils::GetIntegerMapEntry(arguments, "multipleunit", MultipleUnitNone);

		if (multipleUnitID == MultipleUnitNone)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextMultipleUnitDoesNotExist);
			return;
		}

		const LocoConfig multipleUnit = manager.GetMultipleUnit(multipleUnitID);
		if (multipleUnit.GetLocoID() != multipleUnitID)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextMultipleUnitDoesNotExist);
			return;
		}

		HtmlTag content;
		const string& multipleUnitName = multipleUnit.GetName();
		content.AddContent(HtmlTag("h1").AddContent(Languages::TextDeleteMultipleUnit));
		content.AddContent(HtmlTag("p").AddContent(Languages::TextAreYouSureToDelete, multipleUnitName));
		content.AddContent(HtmlTag("form").AddId("editform")
			.AddContent(HtmlTagInputHidden("cmd", "multipleunitdelete"))
			.AddContent(HtmlTagInputHidden("multipleunit", to_string(multipleUnitID))
			));
		content.AddContent(HtmlTagButtonCancel());
		content.AddContent(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientMultipleUnit::HandleMultipleUnitDelete(const map<string, string>& arguments)
	{
		MultipleUnitID multipleUnitID = Utils::Utils::GetIntegerMapEntry(arguments, "multipleunit", MultipleUnitNone);
		const LocoConfig multipleUnit = manager.GetMultipleUnit(multipleUnitID);
		if (multipleUnit.GetLocoID() != multipleUnitID)
		{
			client.ReplyResponse(WebClientReply::ResponseError, Languages::TextMultipleUnitDoesNotExist);
			return;
		}

		const string& name = multipleUnit.GetName();
		string result;
		if (!manager.MultipleUnitDelete(multipleUnitID, result))
		{
			client.ReplyResponse(WebClientReply::ResponseError, result);
			return;
		}

		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextMultipleUnitDeleted, name);
	}
}} // namespace Server::Web

