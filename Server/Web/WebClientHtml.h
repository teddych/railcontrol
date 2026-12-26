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
#include <vector>

#include "DataModel/AccessoryBase.h"
#include "DataModel/LayoutItem.h"
#include "DataModel/Relation.h"
#include "DataTypes.h"
#include "Manager.h"
#include "Server/Web/HtmlTag.h"

namespace Server { namespace Web
{
	// HTML helpers that need data of the manager and that are used by several web client parts.
	class WebClientHtml
	{
		public:
			WebClientHtml() = delete;
			WebClientHtml& operator=(const WebClientHtml&) = delete;

			inline explicit WebClientHtml(Manager& manager)
			:	manager(manager)
			{
			}

			static inline std::string ProtocolName(const Protocol protocol)
			{
				return ProtocolSymbols[protocol <= ProtocolEnd ? protocol : ProtocolNone];
			}

			HtmlTag HtmlTagSelectSlave(const std::string& prefix,
				const std::vector<DataModel::Relation*>& relations,
				const std::map<std::string,ObjectID>& options,
				const bool allowNew = true) const;

			inline HtmlTag HtmlTagTabPosition(const DataModel::LayoutItem::LayoutPosition posx,
				const DataModel::LayoutItem::LayoutPosition posy,
				const DataModel::LayoutItem::LayoutPosition posz,
				const DataModel::LayoutItem::Visible visible) const
			{
				return HtmlTagTabPosition(posx, posy, posz, DataModel::LayoutItem::RotationNotRelevant, visible);
			}

			HtmlTag HtmlTagTabPosition(const DataModel::LayoutItem::LayoutPosition posx,
				const DataModel::LayoutItem::LayoutPosition posy,
				const DataModel::LayoutItem::LayoutPosition posz,
				const DataModel::LayoutItem::LayoutRotation rotation = DataModel::LayoutItem::RotationNotRelevant,
				const DataModel::LayoutItem::Visible visible = DataModel::LayoutItem::VisibleNotRelevant) const;

			HtmlTag HtmlTagControlLoco(ControlID& controlId,
				const ObjectID objectID) const;

			HtmlTag HtmlTagControlMultipleUnit(ControlID& controlId,
				const ObjectID objectID) const;

			HtmlTag HtmlTagControlAccessory(ControlID& controlID,
				const std::string& objectType,
				const ObjectID objectID) const;

			HtmlTag HtmlTagControlFeedback(ControlID& controlId) const;

			// Addresses used by an accessory, switch or signal with the given base address:
			// the base address and the additional addresses of three way switches and signals.
			// The address offsets of an existing signal are used, if its type is not changed.
			std::vector<Address> AccessoryBaseAddresses(const DataModel::ObjectIdentifier& identifier,
				const Address address,
				const DataModel::AccessoryType accessoryType) const;

			// Content of the element address_used of the accessory, switch and signal dialogs:
			// the name of an other object that already uses one of the addresses or nothing.
			HtmlTag HtmlTagAddressUsed(const ControlID controlID,
				const Protocol protocol,
				const Address address,
				const DataModel::ObjectIdentifier& identifier,
				const DataModel::AccessoryType accessoryType) const;

			// Content of the element address_used of the loco dialog:
			// the name of an other loco that already uses the address or nothing.
			HtmlTag HtmlTagLocoAddressUsed(const ControlID controlID,
				const Protocol protocol,
				const Address address,
				const LocoID locoID) const;

			HtmlTag HtmlTagSelectFeedbackForTrack(const unsigned int counter,
				const TrackID trackID,
				const FeedbackID feedbackID = FeedbackNone) const;

			HtmlTag HtmlTagRelationSignalState(const std::string& name,
				const SignalID signalId,
				const DataModel::Relation::Data data = DataModel::SignalStateStop) const;

			HtmlTag HtmlTagMatchKeyProtocolLoco(const ControlID controlID,
				const std::string& selectedMatchKey,
				const Protocol selectedProtocol) const;

			HtmlTag HtmlTagMatchKeyProtocolAccessory(const ControlID controlID,
				const std::string& selectedMatchKey,
				const Protocol selectedProtocol) const;

			HtmlTag HtmlTagMatchKeyFeedback(const ControlID controlID,
				const std::string& selectedMatchKey) const;

			HtmlTag HtmlTagFeedbackDeviceBus(const ControlID controlID,
				const FeedbackDevice device,
				const FeedbackBus bus) const;

			HtmlTag HtmlTagLocoSelector(const std::string& selector,
				const LocoID locoID = LocoNone) const;

			HtmlTag HtmlTagLayerSelector(const LayerID layerID = LayerNone) const;

			std::vector<DataModel::Relation*> ConvertSlaveIDVectorToRelation(const MultipleUnitID multipleUnitID,
				const std::vector<LocoID>& slaveIDs) const;

		private:
			// The protocol that the protocol selector shows: the given one or the first one, if the given one is not available.
			static Protocol SelectedProtocol(const std::map<std::string,Protocol>& protocolMap,
				const Protocol protocol);

			HtmlTag HtmlTagPosition(const DataModel::LayoutItem::LayoutPosition posx,
				const DataModel::LayoutItem::LayoutPosition posy,
				const DataModel::LayoutItem::LayoutPosition posz) const;

			HtmlTag HtmlTagPosition(const DataModel::LayoutItem::LayoutPosition posx,
				const DataModel::LayoutItem::LayoutPosition posy,
				const DataModel::LayoutItem::LayoutPosition posz,
				const DataModel::LayoutItem::Visible visible) const;

			Manager& manager;
	};
}} // namespace Server::Web

