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
#include "Server/Web/WebServer.h"
#include "Utils/Integer.h"
#include "Utils/QrCode.h"
#include "Utils/Utils.h"
#include "Version.h"
#include "Server/Web/WebClientSettings.h"

using namespace DataModel;
using LayoutPosition = DataModel::LayoutItem::LayoutPosition;
using LayoutRotation = DataModel::LayoutItem::LayoutRotation;
using Visible = DataModel::LayoutItem::Visible;
using std::map;
using std::string;
using std::to_string;

namespace Server { namespace Web
{
	void WebClientSettings::RegisterCommands(WebClientCommands& commands)
	{
		commands.Add("settingsedit", [this](const Arguments&) { HandleSettingsEdit(); });
		commands.Add("settingssave", [this](const Arguments& arguments) { HandleSettingsSave(arguments); });
		commands.Add("timestamp", [this](const Arguments& arguments) { HandleTimestamp(arguments); });
		commands.Add("qrcode", [this](const Arguments& arguments) { HandleQrCode(arguments); });
	}

	void WebClientSettings::HandleSettingsEdit()
	{
		const StartupInitLocos startupInitLocos = manager.GetStartupInitLocos();
		const DataModel::AccessoryPulseDuration defaultAccessoryDuration = manager.GetDefaultAccessoryDuration();
		const bool executeAccessory = manager.GetExecuteAccessory();
		const bool autoAddFeedback = manager.GetAutoAddFeedback();
		const bool stopOnFeedbackInFreeTrack = manager.GetStopOnFeedbackInFreeTrack();
		const DataModel::SelectRouteApproach selectRouteApproach = manager.GetSelectRouteApproach();
		const DataModel::LocoBase::NrOfTracksToReserve nrOfTracksToReserve = manager.GetNrOfTracksToReserve();

		HtmlTag content;
		content.AddChildTag(HtmlTag("h1").AddContent(Languages::TextSettings).AddId("popup_title"));
		HtmlTag tabMenu("div");
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("basic", Languages::TextBasic, true));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("startup", Languages::TextStartup));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("feedback", Languages::TextFeedback));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("accessory", Languages::TextAccessory));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("automode", Languages::TextAutomode));
		tabMenu.AddChildTag(WebClientStatic::HtmlTagTabMenuItem("database", Languages::TextDatabase));
		{
			const Languages::Language lang = Languages::GetDefaultLanguage();
			const string shortcutsLabel = (lang == Languages::DE) ? "Tastatur" : ((lang == Languages::ES) ? "Teclado" : "Shortcuts");
			HtmlTag shortcutsTabBtn("button");
			shortcutsTabBtn.AddClass("tab_button");
			shortcutsTabBtn.AddId("tab_button_shortcuts");
			shortcutsTabBtn.AddAttribute("onclick", "ShowTab('shortcuts');");
			shortcutsTabBtn.AddContent(shortcutsLabel);
			tabMenu.AddChildTag(shortcutsTabBtn);
		}
		content.AddChildTag(tabMenu);

		HtmlTag formContent("form");
		formContent.AddId("editform");
		formContent.AddChildTag(HtmlTagInputHidden("cmd", "settingssave"));

		HtmlTag basicContent("div");
		basicContent.AddId("tab_basic");
		basicContent.AddClass("tab_content");
		basicContent.AddChildTag(WebClientStatic::HtmlTagLanguage());
		basicContent.AddChildTag(WebClientStatic::HtmlTagLogLevel());

		const map<string,string>& browserUrls = server.GetBrowserUrls();
		string defaultClientUrl;

		if (browserUrls.size() == 1)
		{
			// only one URL available: no selection needed
			defaultClientUrl = browserUrls.begin()->first;
			basicContent.AddChildTag(HtmlTagInputHidden("defaultclienturl", defaultClientUrl));
		}
		else if (browserUrls.size() > 1)
		{
			const string& savedUrl = manager.GetDefaultClientUrl();
			if (browserUrls.count(savedUrl) == 1)
			{
				defaultClientUrl = savedUrl;
			}
			else
			{
				defaultClientUrl = browserUrls.begin()->first;
				for (const auto& entry : browserUrls)
				{
					const string& u = entry.first;
					if (u.find("localhost") == string::npos && u.find("127.0.0.1") == string::npos && u.find("[::1]") == string::npos)
					{
						defaultClientUrl = u;
						break;
					}
				}
			}
			HtmlTag urlSelector("div");
			urlSelector.AddClass("input_select_with_label");
			urlSelector.AddChildTag(HtmlTagLabel(Languages::TextDefaultClientUrl, "s_defaultclienturl"));
			urlSelector.AddChildTag(HtmlTagSelect("defaultclienturl", browserUrls, defaultClientUrl).AddAttribute("onchange", "loadQrCode();"));
			basicContent.AddChildTag(urlSelector);
		}

		if (defaultClientUrl.size() > 0)
		{
			HtmlTag qrCodeContent("div");
			qrCodeContent.AddClass("qrcode");
			qrCodeContent.AddChildTag(HtmlTagLabel(Languages::TextQrCodeConnectHint));
			qrCodeContent.AddChildTag(HtmlTag("div").AddId("qrcode").AddChildTag(HtmlTagQrCode(defaultClientUrl)));
			basicContent.AddChildTag(qrCodeContent);
		}

		formContent.AddChildTag(basicContent);

		HtmlTag startupContent("div");
		startupContent.AddId("tab_startup");
		startupContent.AddClass("tab_content");
		startupContent.AddClass("hidden");
		startupContent.AddChildTag(WebClientStatic::HtmlTagStartupLocos(startupInitLocos));
		formContent.AddChildTag(startupContent);

		HtmlTag accessoryContent("div");
		accessoryContent.AddId("tab_accessory");
		accessoryContent.AddClass("tab_content");
		accessoryContent.AddClass("hidden");
		accessoryContent.AddChildTag(WebClientStatic::HtmlTagDuration(defaultAccessoryDuration, Languages::TextDefaultSwitchingDuration));
		accessoryContent.AddChildTag(WebClientStatic::HtmlTagSelectExecuteAccessory(executeAccessory));
		formContent.AddChildTag(accessoryContent);

		HtmlTag feedbackContent("div");
		feedbackContent.AddId("tab_feedback");
		feedbackContent.AddClass("tab_content");
		feedbackContent.AddClass("hidden");
		feedbackContent.AddChildTag(HtmlTagInputCheckboxWithLabel("autoaddfeedback", Languages::TextAutomaticallyAddUnknownFeedbacks, "autoaddfeedback", autoAddFeedback));
		feedbackContent.AddChildTag(HtmlTagInputCheckboxWithLabel("stoponfeedbackinfreetrack", Languages::TextStopOnFeedbackInFreeTrack, "stoponfeedbackinfreetrack", stopOnFeedbackInFreeTrack));
		formContent.AddChildTag(feedbackContent);

		HtmlTag automodeContent("div");
		automodeContent.AddId("tab_automode");
		automodeContent.AddClass("tab_content");
		automodeContent.AddClass("hidden");
		automodeContent.AddChildTag(WebClientStatic::HtmlTagSelectSelectRouteApproach(selectRouteApproach, false));
		automodeContent.AddChildTag(WebClientStatic::HtmlTagNrOfTracksToReserve(nrOfTracksToReserve));
		formContent.AddChildTag(automodeContent);

		HtmlTag databaseContent("div");
		databaseContent.AddId("tab_database");
		databaseContent.AddClass("tab_content");
		databaseContent.AddClass("hidden");
		databaseContent.AddChildTag(HtmlTag("p").AddContent(Languages::TextExportDatabaseDescription));
		string locoBaseName;
		if (manager.IsAnyLocoBaseInAutoMode(locoBaseName))
		{
			databaseContent.AddChildTag(HtmlTag("p").AddContent(Logger::Logger::Format(Languages::GetText(Languages::TextCanNotExportLocoInAutomode), locoBaseName)));
		}
		else
		{
			databaseContent.AddChildTag(HtmlTag("button")
				.AddClass("text_button")
				.AddAttribute("type", "button")
				.AddAttribute("name", "skip_exportdatabase")
				.AddAttribute("onclick", "window.location.href = '/?cmd=exportdatabase'; return false;")
				.AddContent(Languages::TextExportDatabase));
		}
		formContent.AddChildTag(databaseContent);

		HtmlTag shortcutsContent("div");
		shortcutsContent.AddId("tab_shortcuts");
		shortcutsContent.AddClass("tab_content");
		shortcutsContent.AddClass("hidden");
		formContent.AddChildTag(shortcutsContent);

		content.AddChildTag(HtmlTag("div").AddClass("popup_content").AddChildTag(formContent));
		content.AddChildTag(HtmlTagButtonCancel());
		content.AddChildTag(HtmlTagButtonOK());
		client.ReplyHtmlWithHeader(content);
	}

	void WebClientSettings::HandleSettingsSave(const map<string, string>& arguments)
	{
		const Languages::Language language = static_cast<Languages::Language>(Utils::Utils::GetIntegerMapEntry(arguments, "language", Languages::EN));
		const Logger::Logger::Level logLevel = static_cast<Logger::Logger::Level>(Utils::Utils::GetIntegerMapEntry(arguments, "loglevel", Logger::Logger::LevelInfo));
		const StartupInitLocos startupInitLocos = static_cast<StartupInitLocos>(Utils::Utils::GetIntegerMapEntry(arguments, "startupinitlocos", StartupInitLocosAll));
		const DataModel::AccessoryPulseDuration defaultAccessoryDuration = Utils::Utils::GetIntegerMapEntry(arguments, "duration", manager.GetDefaultAccessoryDuration());
		const bool executeAccessory = Utils::Utils::GetBoolMapEntry(arguments, "executeaccessory", manager.GetExecuteAccessory());
		const bool autoAddFeedback = Utils::Utils::GetBoolMapEntry(arguments, "autoaddfeedback", manager.GetAutoAddFeedback());
		const bool stopOnFeedbackInFreeTrack = Utils::Utils::GetBoolMapEntry(arguments, "stoponfeedbackinfreetrack", manager.GetStopOnFeedbackInFreeTrack());
		const DataModel::SelectRouteApproach selectRouteApproach = static_cast<DataModel::SelectRouteApproach>(Utils::Utils::GetIntegerMapEntry(arguments, "selectrouteapproach", DataModel::SelectRouteRandom));
		const DataModel::Loco::NrOfTracksToReserve nrOfTracksToReserve = static_cast<DataModel::Loco::NrOfTracksToReserve>(Utils::Utils::GetIntegerMapEntry(arguments, "nroftrackstoreserve", DataModel::Loco::ReserveOne));
		const string defaultClientUrl = Utils::Utils::GetStringMapEntry(arguments, "defaultclienturl", manager.GetDefaultClientUrl());
		manager.SettingsSave(language,
			logLevel,
			defaultClientUrl,
			startupInitLocos,
			defaultAccessoryDuration,
			executeAccessory,
			autoAddFeedback,
			stopOnFeedbackInFreeTrack,
			selectRouteApproach,
			nrOfTracksToReserve);
		client.ReplyResponse(WebClientReply::ResponseInfo, Languages::TextSettingsSaved);
	}

	void WebClientSettings::HandleQrCode(const map<string, string>& arguments)
	{
		client.ReplyHtmlWithHeader(HtmlTagQrCode(Utils::Utils::GetStringMapEntry(arguments, "url")));
	}

	HtmlTag WebClientSettings::HtmlTagQrCode(const string& url) const
	{
		// only URLs of this server are allowed
		if (server.GetBrowserUrls().count(url) != 1)
		{
			return HtmlTag();
		}
		const Utils::QrCode qrCode(url);
		if (!qrCode.IsValid())
		{
			return HtmlTag();
		}
		// returns the SVG code of the QR code
		return HtmlTag().AddContent(qrCode.GetSvg(4, 250));
	}

	void WebClientSettings::HandleTimestamp(__attribute__((unused)) const map<string, string>& arguments)
	{
#ifdef __CYGWIN__
		client.ReplyHtmlWithHeaderAndParagraph(Languages::TextTimestampNotSet);
#else
		const time_t timestamp = Utils::Utils::GetIntegerMapEntry(arguments, "timestamp", 0);
		if (timestamp == 0)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextTimestampNotSet);
			return;
		}
		struct timeval tv;
		int ret = gettimeofday(&tv, nullptr);
		if (ret != 0 || tv.tv_sec > GetVersionInfoCompileTimestamp())
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextTimestampAlreadySet);
			return;
		}

		tv.tv_sec = timestamp;
		ret = settimeofday(&tv, nullptr);
		if (ret != 0)
		{
			client.ReplyHtmlWithHeaderAndParagraph(Languages::TextTimestampNotSet);
			return;
		}
		client.ReplyHtmlWithHeaderAndParagraph(Languages::TextTimestampSet);
#endif
	}
}} // namespace Server::Web

