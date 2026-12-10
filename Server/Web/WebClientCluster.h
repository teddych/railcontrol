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

#include "DataModel/Relation.h"
#include "Manager.h"
#include "Server/Web/WebClientBase.h"

namespace Server { namespace Web
{
	class WebClientCluster : public WebClientBase
	{
		public:
			WebClientCluster() = delete;
			WebClientCluster(const WebClientCluster&) = delete;
			WebClientCluster& operator=(const WebClientCluster&) = delete;

			inline WebClientCluster(Manager& manager, WebClientReply& client, Logger::Logger* logger)
			:	WebClientBase(manager, client, logger)
			{
			}

			void RegisterCommands(WebClientCommands& commands) override;

			void HandleClusterList();

			static HtmlTag HtmlTagSelectTrackEntry(const std::string& priority,
				const TrackID trackID,
				const std::map<std::string,ObjectID>& trackOptions,
				const DataModel::Relation::Data inverted,
				const std::map<std::string,ObjectID>& invertedOptions);

			HtmlTag HtmlTagSelectTrack(const std::vector<DataModel::Relation*>& relations,
				const ClusterID clusterID) const;

			void HandleClusterEdit(const std::map<std::string,std::string>& arguments);

			void HandleClusterSave(const std::map<std::string,std::string>& arguments);

			void HandleClusterAskDelete(const std::map<std::string,std::string>& arguments);

			void HandleClusterDelete(const std::map<std::string,std::string>& arguments);

			std::map<std::string,ObjectID> GetTrackOptions(const ClusterID clusterId = ClusterNone) const;
	};

}} // namespace Server::Web

