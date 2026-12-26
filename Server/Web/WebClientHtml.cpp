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
#include <map>
#include <string>
#include <vector>

#include "DataModel/AccessoryConfig.h"
#include "DataModel/DataModel.h"
#include "DataModel/FeedbackConfig.h"
#include "DataModel/LocoConfig.h"
#include "Hardware/HardwareHandler.h"
#include "Server/Web/HtmlTagButton.h"
#include "Server/Web/HtmlTagInputCheckboxWithLabel.h"
#include "Server/Web/HtmlTagInputHidden.h"
#include "Server/Web/HtmlTagInputIntegerWithLabel.h"
#include "Server/Web/HtmlTagInputTextWithLabel.h"
#include "Server/Web/HtmlTagSelect.h"
#include "Server/Web/HtmlTagSelectWithLabel.h"
#include "Server/Web/WebClientHtml.h"
#include "Server/Web/WebClientStatic.h"

using namespace DataModel;
using LayoutPosition = DataModel::LayoutItem::LayoutPosition;
using LayoutRotation = DataModel::LayoutItem::LayoutRotation;
using Visible = DataModel::LayoutItem::Visible;
using std::map;
using std::string;
using std::to_string;
using std::vector;

namespace Server { namespace Web
{
	HtmlTag WebClientHtml::HtmlTagMatchKeyProtocolLoco(const ControlID controlId,
		const string& selectedMatchKey,
		const Protocol selectedProtocol) const
	{
		HtmlTag content;
		map<string,LocoConfig> matchKeyMap = manager.GetUnmatchedLocosOfControl(controlId, selectedMatchKey);
		content.AddChildTag(WebClientStatic::HtmlTagMatchKey(matchKeyMap, selectedMatchKey));
		map<string,Protocol> protocolMap = manager.LocoProtocolsOfControl(controlId);
		content.AddChildTag(WebClientStatic::HtmlTagProtocol(protocolMap, selectedProtocol, "checkLocoAddress();"));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagMatchKeyProtocolAccessory(const ControlID controlId,
		const string& selectedMatchKey,
		const Protocol selectedProtocol) const
	{
		HtmlTag content;
		map<string,AccessoryConfig> matchKeyMap = manager.GetUnmatchedAccessoriesOfControl(controlId, selectedMatchKey);
		content.AddChildTag(WebClientStatic::HtmlTagMatchKey(matchKeyMap, selectedMatchKey));
		map<string,Protocol> protocolMap = manager.AccessoryProtocolsOfControl(controlId);
		content.AddChildTag(WebClientStatic::HtmlTagProtocol(protocolMap, selectedProtocol, "checkAccessoryAddress();"));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagMatchKeyFeedback(const ControlID controlId,
		const string& selectedMatchKey) const
	{
		HtmlTag content;
		map<string,FeedbackConfig> matchKeyMap = manager.GetUnmatchedFeedbacksOfControl(controlId, selectedMatchKey);
		content.AddChildTag(WebClientStatic::HtmlTagMatchKey(matchKeyMap, selectedMatchKey));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagFeedbackDeviceBus(const ControlID controlID,
		const FeedbackDevice device,
		const FeedbackBus bus) const
	{
		HtmlTag content;
		const Hardware::Capabilities capabilities = manager.GetCapabilities(controlID);
		if (capabilities & Hardware::CapabilityFeedbackDeviceBus)
		{
			content.AddChildTag(HtmlTagInputIntegerWithLabel("device", Languages::TextDevice, device, 0, 255));
			content.AddChildTag(HtmlTagInputIntegerWithLabel("bus", Languages::TextBus, bus, 0, 3));
		}
		else
		{
			content.AddChildTag(HtmlTagInputHidden("device", "0"));
			content.AddChildTag(HtmlTagInputHidden("bus", "0"));
		}
		return content;
	}

	vector<Address> WebClientHtml::AccessoryBaseAddresses(const ObjectIdentifier& identifier,
		const Address address,
		const AccessoryType accessoryType) const
	{
		vector<Address> addresses;
		addresses.push_back(address);
		switch (identifier.GetObjectType())
		{
			case ObjectTypeSwitch:
				if (accessoryType == SwitchTypeThreeWay)
				{
					addresses.push_back(address + 1);
				}
				break;

			case ObjectTypeSignal:
			{
				Signal signalDummy(&manager, SignalNone);
				const Signal* signal = manager.GetSignal(identifier.GetObjectID());
				if ((signal == nullptr) || (signal->GetAccessoryType() != accessoryType))
				{
					signalDummy.SetAccessoryType(accessoryType);
					signal = &signalDummy;
				}
				for (AddressOffset state = 0; state <= SignalStateMax; ++state)
				{
					const AddressOffset offset = signal->GetStateAddressOffset(static_cast<AccessoryState>(state));
					if (offset < 0)
					{
						continue;
					}
					const Address signalAddress = address + (offset >> 1);
					if (std::find(addresses.begin(), addresses.end(), signalAddress) == addresses.end())
					{
						addresses.push_back(signalAddress);
					}
				}
				break;
			}

			default:
				break;
		}
		return addresses;
	}

	HtmlTag WebClientHtml::HtmlTagAddressUsed(const ControlID controlID,
		const Protocol protocol,
		const Address address,
		const ObjectIdentifier& identifier,
		const AccessoryType accessoryType) const
	{
		if ((controlID == ControlIdNone) || (address == AddressNone))
		{
			return HtmlTag();
		}
		const Protocol usedProtocol = SelectedProtocol(manager.AccessoryProtocolsOfControl(controlID), protocol);
		const vector<Address> addresses = AccessoryBaseAddresses(identifier, address, accessoryType);
		const string name = manager.GetAccessoryBaseNameUsingAddresses(controlID, usedProtocol, addresses, identifier);
		if (name.size() == 0)
		{
			return HtmlTag();
		}
		return HtmlTagInputTextWithLabel("addressused", Languages::TextAddressAlreadyUsedBy, name, HtmlTagInput::StyleDisabled);
	}

	HtmlTag WebClientHtml::HtmlTagLocoAddressUsed(const ControlID controlID,
		const Protocol protocol,
		const Address address,
		const LocoID locoID) const
	{
		if ((controlID == ControlIdNone) || (address == AddressNone))
		{
			return HtmlTag();
		}
		const Protocol usedProtocol = SelectedProtocol(manager.LocoProtocolsOfControl(controlID), protocol);
		const string name = manager.GetLocoNameUsingAddress(controlID, usedProtocol, address, locoID);
		if (name.size() == 0)
		{
			return HtmlTag();
		}
		return HtmlTagInputTextWithLabel("addressused", Languages::TextAddressAlreadyUsedBy, name, HtmlTagInput::StyleDisabled);
	}

	Protocol WebClientHtml::SelectedProtocol(const map<string,Protocol>& protocolMap,
		const Protocol protocol)
	{
		// the protocol selector shows the first protocol, if the given one is not available
		if (protocolMap.size() == 0)
		{
			return protocol;
		}
		for (const std::pair<const string,Protocol>& entry : protocolMap)
		{
			if (entry.second == protocol)
			{
				return protocol;
			}
		}
		return protocolMap.begin()->second;
	}

	HtmlTag WebClientHtml::HtmlTagPosition(const LayoutPosition posx,
		const LayoutPosition posy,
		const LayoutPosition posz) const
	{
		HtmlTag content("div");
		content.AddId("position");
		content.AddChildTag(HtmlTagInputIntegerWithLabel("posx", Languages::TextPosX, Languages::TextHintPositionMove, posx, 0, 255));
		content.AddChildTag(HtmlTagInputIntegerWithLabel("posy", Languages::TextPosY, Languages::TextHintPositionMove, posy, 0, 255));
		map<string,LayerID> layerList = manager.LayerListByName();
		content.AddChildTag(HtmlTagSelectWithLabel("posz", Languages::TextPosZ, layerList, posz));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagPosition(const LayoutPosition posx,
		const LayoutPosition posy,
		const LayoutPosition posz,
		const Visible visible) const
	{
		HtmlTag content;
		HtmlTagInputCheckboxWithLabel checkboxVisible("visible", Languages::TextVisible, "visible", static_cast<bool>(visible));
		checkboxVisible.AddId("visible");
		checkboxVisible.AddAttribute("onchange", "onChangeCheckboxShowHide('visible', 'position');");
		content.AddChildTag(checkboxVisible);
		HtmlTag posDiv = HtmlTagPosition(posx, posy, posz);
		if (visible == DataModel::LayoutItem::VisibleNo)
		{
			posDiv.AddAttribute("hidden");
		}
		content.AddChildTag(posDiv);
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagSelectSlave(const string& prefix,
		const vector<Relation*>& relations,
		const map<string,ObjectID>& options,
		const bool allowNew) const
	{
		HtmlTag content("div");
		content.AddId("tab_" + prefix + "s");
		content.AddClass("tab_content");
		content.AddClass("hidden");

		HtmlTag div("div");
		div.AddChildTag(HtmlTagInputHidden(prefix + "counter", to_string(relations.size())));
		div.AddId(prefix + "s");

		unsigned int counter = 1;
		for (Relation* relation : relations)
		{
			ObjectID objectID = relation->ObjectID2();
			div.AddChildTag(WebClientStatic::HtmlTagSlaveEntry(prefix, to_string(counter), objectID, options));
			++counter;
		}
		div.AddChildTag(HtmlTag("div").AddId(prefix + "_new_" + to_string(counter)));

		content.AddChildTag(div);
		if (allowNew)
		{
			HtmlTagButton newTrackButton(Languages::TextNew, "new" + prefix);
			newTrackButton.AddAttribute("onclick", "addSlave('" + prefix + "');return false;");
			newTrackButton.AddClass("wide_button");
			content.AddChildTag(newTrackButton);
		}
		content.AddChildTag(HtmlTag("br"));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagSelectFeedbackForTrack(const unsigned int counter,
		const TrackID trackID,
		const FeedbackID feedbackID) const
	{
		string counterString = to_string(counter);
		HtmlTag content("div");
		content.AddId("feedback_container_" + counterString);
		HtmlTagButton deleteButton(Languages::TextDelete, "delete_feedback_" + counterString);
		deleteButton.AddAttribute("onclick", "deleteElement('feedback_container_" + counterString + "');return false;");
		deleteButton.AddClass("wide_button");
		content.AddChildTag(deleteButton);

		map<string, Feedback*> feedbacks = manager.FeedbackListByName();
		map<string, FeedbackID> feedbackOptions;
		for (std::pair<const string, Feedback*>& feedback : feedbacks)
		{
			const Track* track = feedback.second->GetTrack();
			if ((!track) || (track->GetID() != trackID))
			{
				continue;
			}
			feedbackOptions[feedback.first] = feedback.second->GetID();
		}
		content.AddChildTag(HtmlTagSelect("feedback_" + counterString, feedbackOptions, feedbackID));
		content.AddChildTag(HtmlTag("div").AddId("div_feedback_" + to_string(counter + 1)));
		return content;
	}

	HtmlTag WebClientHtml::HtmlTagControlLoco(ControlID& controlId,
		const ObjectID objectID) const
	{
		std::map<ControlID,string> controls = manager.ControlListNames(Hardware::CapabilityLoco);
		return WebClientStatic::HtmlTagControl(controls, controlId, "loco", objectID);
	}

	HtmlTag WebClientHtml::HtmlTagControlMultipleUnit(ControlID& controlId,
		const ObjectID objectID) const
	{
		std::map<ControlID,string> controls = manager.ControlListNames(Hardware::CapabilityMultipleUnit);
		controls[ControlNone] = Languages::GetText(Languages::TextIndependentOfControl);
		return WebClientStatic::HtmlTagControl(controls, controlId, "multipleunit", objectID);
	}

	HtmlTag WebClientHtml::HtmlTagControlAccessory(ControlID& controlID,
		const string& objectType,
		const ObjectID objectID) const
	{
		std::map<ControlID,string> controls = manager.ControlListNames(Hardware::CapabilityAccessory);
		return WebClientStatic::HtmlTagControl(controls, controlID, objectType, objectID);
	}

	HtmlTag WebClientHtml::HtmlTagControlFeedback(ControlID& controlId) const
	{
		std::map<ControlID,string> controls = manager.ControlListNames(Hardware::CapabilityFeedback);
		return WebClientStatic::HtmlTagControlFeedback(controls, controlId);
	}

	HtmlTag WebClientHtml::HtmlTagTabPosition(const LayoutPosition posx,
		const LayoutPosition posy,
		const LayoutPosition posz,
		const LayoutRotation rotation,
		const Visible visible) const
	{
		HtmlTag positionContent("div");
		positionContent.AddId("tab_position");
		positionContent.AddClass("tab_content");
		positionContent.AddClass("hidden");
		if (visible == DataModel::LayoutItem::VisibleNotRelevant)
		{
			positionContent.AddChildTag(HtmlTagPosition(posx, posy, posz));
		}
		else
		{
			positionContent.AddChildTag(HtmlTagPosition(posx, posy, posz, visible));
		}
		if (rotation != DataModel::LayoutItem::RotationNotRelevant)
		{
			positionContent.AddChildTag(WebClientStatic::HtmlTagRotation(rotation));
		}
		return positionContent;
	}

	HtmlTag WebClientHtml::HtmlTagRelationSignalState(const string& name,
		const SignalID signalId,
		const DataModel::Relation::Data data) const
	{
		map<DataModel::AccessoryState,DataModel::Signal::StateOption> stateOptions;
		Signal* signal = manager.GetSignal(signalId);
		if (signal != nullptr)
		{
			stateOptions = signal->GetStateOptions();
		}

		return HtmlTagSelect(name + "_state", stateOptions, static_cast<DataModel::AccessoryState>(data)).AddClass("select_relation_state");
	}

	HtmlTag WebClientHtml::HtmlTagLocoSelector(const string& selector,
		const LocoID locoID) const
	{
		map<string,LocoID> options = manager.LocoBaseIdsByName();
		if (options.size() != 1)
		{
			options["-"] = LocoNone;
		}
		return HtmlTagSelect("loco_" + selector, options, locoID).AddAttribute("onchange", "loadLoco(" + selector + ");");
	}

	HtmlTag WebClientHtml::HtmlTagLayerSelector(const LayerID layerID) const
	{
		map<string,LayerID> options = manager.LayerListByNameWithFeedback();
		return HtmlTagSelect("layer", options, layerID).AddAttribute("onchange", "loadLayout();");
	}

	vector<Relation*> WebClientHtml::ConvertSlaveIDVectorToRelation(const MultipleUnitID multipleUnitID,
		const vector<LocoID>& slaveIDs) const
	{
		vector<Relation*> slaves;
		for (const LocoID slaveID : slaveIDs)
		{
			slaves.push_back(new Relation(&manager,
				ObjectIdentifier(ObjectTypeMultipleUnit, multipleUnitID),
				ObjectIdentifier(ObjectTypeLoco, slaveID),
				Relation::RelationTypeMultipleUnitLoco));
		}
		return slaves;
	}
}} // namespace Server::Web

