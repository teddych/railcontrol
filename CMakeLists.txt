cmake_minimum_required(VERSION 3.14)

if(EXISTS "${CMAKE_SOURCE_DIR}/.git")
	find_package(Git QUIET)
	if(NOT Git_FOUND)
		message(WARNING "Git not found")
		return()
	endif()

	execute_process(
		COMMAND ${GIT_EXECUTABLE} describe --tags --abbrev=0
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		OUTPUT_VARIABLE RAILCONTROL_VERSION
		OUTPUT_STRIP_TRAILING_WHITESPACE
	)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} log -1 --format=%H
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_HASH
		OUTPUT_STRIP_TRAILING_WHITESPACE
	)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} log -1 --format=%at
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_TIMESTAMP
		OUTPUT_STRIP_TRAILING_WHITESPACE
	)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} status -s
		COMMAND wc -l
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_DIRTY
		OUTPUT_STRIP_TRAILING_WHITESPACE
	)
else()
	file(READ VERSION_RAILCONTROL RAILCONTROL_VERSION)
	string(STRIP ${RAILCONTROL_VERSION} RAILCONTROL_VERSION)
	file(READ VERSION_GIT_HASH GIT_HASH)
	string(STRIP ${GIT_HASH} GIT_HASH)
	file(READ VERSION_GIT_TIMESTAMP GIT_TIMESTAMP)
	string(STRIP ${GIT_TIMESTAMP} GIT_TIMESTAMP)
	set(GIT_DIRTY 0)
endif()

# Version starts with v
string(REGEX REPLACE "^v" "" RAILCONTROL_VERSION "${RAILCONTROL_VERSION}")

project(railcontrol VERSION ${RAILCONTROL_VERSION})
include(GNUInstallDirs)

STRING(TIMESTAMP COMPILE_TIMESTAMP "%s" UTC)

add_executable(${PROJECT_NAME}
Manager.cpp
Manager.h
Server/Web/WebClient.cpp
Server/Web/WebClient.h
ArgumentHandler.cpp
ArgumentHandler.h
Config.cpp
Config.h
ControlInterface.h
DataModel/Accessory.cpp
DataModel/Accessory.h
DataModel/AccessoryBase.cpp
DataModel/AccessoryBase.h
DataModel/AccessoryConfig.h
DataModel/Cluster.cpp
DataModel/Cluster.h
DataModel/Counter.cpp
DataModel/Counter.h
DataModel/DataModel.h
DataModel/Feedback.cpp
DataModel/Feedback.h
DataModel/FeedbackConfig.h
DataModel/HardwareHandle.cpp
DataModel/HardwareHandle.h
DataModel/Layer.h
DataModel/LayoutItem.cpp
DataModel/LayoutItem.h
DataModel/LockableItem.cpp
DataModel/LockableItem.h
DataModel/Loco.cpp
DataModel/Loco.h
DataModel/LocoBase.cpp
DataModel/LocoBase.h
DataModel/LocoConfig.h
DataModel/LocoFunctions.cpp
DataModel/LocoFunctions.h
DataModel/MultipleUnit.cpp
DataModel/MultipleUnit.h
DataModel/Object.cpp
DataModel/Object.h
DataModel/ObjectIdentifier.cpp
DataModel/ObjectIdentifier.h
DataModel/Relation.cpp
DataModel/Relation.h
DataModel/Route.cpp
DataModel/Route.h
DataModel/Serializable.cpp
DataModel/Serializable.h
DataModel/Signal.cpp
DataModel/Signal.h
DataModel/Switch.cpp
DataModel/Switch.h
DataModel/Text.cpp
DataModel/Text.h
DataModel/Track.cpp
DataModel/Track.h
DataTypes.h
Fallthrough.h
Hardware/AccessoryCache.cpp
Hardware/AccessoryCache.h
Hardware/CS1.h
Hardware/CS2Tcp.cpp
Hardware/CS2Tcp.h
Hardware/CS2Udp.cpp
Hardware/CS2Udp.h
Hardware/Capabilities.h
Hardware/CcSchnitte.cpp
Hardware/CcSchnitte.h
Hardware/DR5000.h
Hardware/DccPpExSerial.cpp
Hardware/DccPpExSerial.h
Hardware/DccPpExTcp.cpp
Hardware/DccPpExTcp.h
Hardware/Ecos.h
Hardware/FeedbackCache.cpp
Hardware/FeedbackCache.h
Hardware/HardwareHandler.cpp
Hardware/HardwareHandler.h
Hardware/HardwareInterface.h
Hardware/HardwareParams.h
Hardware/Hsi88.cpp
Hardware/Hsi88.h
Hardware/Intellibox.h
Hardware/Intellibox2.h
Hardware/LocoCache.cpp
Hardware/LocoCache.h
Hardware/LocoNetAdapter63120.h
Hardware/LocoNetAdapter63820.h
Hardware/M6051.cpp
Hardware/M6051.h
Hardware/MasterControl.h
Hardware/MasterControl2.h
Hardware/OpenDcc.h
Hardware/Protocols/DccPpEx.cpp
Hardware/Protocols/DccPpEx.h
Hardware/Protocols/DecoderDataMfx.h
Hardware/Protocols/DecoderHandlerMfx.cpp
Hardware/Protocols/DecoderHandlerMfx.h
Hardware/Protocols/EsuCAN.cpp
Hardware/Protocols/EsuCAN.h
Hardware/Protocols/LocoNet.cpp
Hardware/Protocols/LocoNet.h
Hardware/Protocols/LocoNetLocoCache.h
Hardware/Protocols/MaerklinCAN.h
Hardware/Protocols/MaerklinCANCommon.cpp
Hardware/Protocols/MaerklinCANCommon.h
Hardware/Protocols/P50x.cpp
Hardware/Protocols/P50x.h
Hardware/Protocols/P50xCache.h
Hardware/Protocols/P50xEthernet.h
Hardware/Protocols/P50xSerial.h
Hardware/Protocols/P50xUhlenbrock.h
Hardware/Protocols/Z21.cpp
Hardware/Protocols/Z21.h
Hardware/Protocols/Z21FeedbackCache.h
Hardware/Protocols/Z21LocoCache.h
Hardware/Protocols/Z21TurnoutCache.h
Hardware/RedBox.h
Hardware/Rektor.h
Hardware/TwinCenter.h
Hardware/Virtual.cpp
Hardware/Virtual.h
Hardware/Z21.h
Hardware/ZLib.cpp
Hardware/ZLib.h
Languages.cpp
Languages.h
Logger/Logger.cpp
Logger/Logger.h
Logger/LoggerClient.h
Logger/LoggerClientConsole.h
Logger/LoggerClientFile.h
Logger/LoggerClientTcp.h
Logger/LoggerServer.cpp
Logger/LoggerServer.h
Network/Select.h
Network/Serial.cpp
Network/Serial.h
Network/TcpClient.cpp
Network/TcpClient.h
Network/TcpConnection.cpp
Network/TcpConnection.h
Network/TcpServer.cpp
Network/TcpServer.h
Network/UdpClient.h
Network/UdpConnection.cpp
Network/UdpConnection.h
Network/UdpServer.cpp
Network/UdpServer.h
RailControl.cpp
RailControl.h
Server/CS2/CS2Client.cpp
Server/CS2/CS2Client.h
Server/CS2/CS2Server.cpp
Server/CS2/CS2Server.h
Server/Web/HtmlTag.cpp
Server/Web/HtmlTag.h
Server/Web/HtmlTagAccessory.cpp
Server/Web/HtmlTagAccessory.h
Server/Web/HtmlTagButton.cpp
Server/Web/HtmlTagButton.h
Server/Web/HtmlTagButtonCancel.h
Server/Web/HtmlTagButtonCommand.cpp
Server/Web/HtmlTagButtonCommand.h
Server/Web/HtmlTagButtonCommandFullScreen.cpp
Server/Web/HtmlTagButtonCommandFullScreen.h
Server/Web/HtmlTagButtonCommandPressRelease.cpp
Server/Web/HtmlTagButtonCommandPressRelease.h
Server/Web/HtmlTagButtonCommandToggle.cpp
Server/Web/HtmlTagButtonCommandToggle.h
Server/Web/HtmlTagButtonCommandWide.h
Server/Web/HtmlTagButtonOK.h
Server/Web/HtmlTagButtonPopup.cpp
Server/Web/HtmlTagButtonPopup.h
Server/Web/HtmlTagButtonPopupWide.h
Server/Web/HtmlTagCounter.cpp
Server/Web/HtmlTagCounter.h
Server/Web/HtmlTagFeedback.cpp
Server/Web/HtmlTagFeedback.h
Server/Web/HtmlTagInput.cpp
Server/Web/HtmlTagInput.h
Server/Web/HtmlTagInputCheckbox.h
Server/Web/HtmlTagInputCheckboxWithLabel.h
Server/Web/HtmlTagInputDelay.cpp
Server/Web/HtmlTagInputDelay.h
Server/Web/HtmlTagInputHidden.h
Server/Web/HtmlTagInputInteger.cpp
Server/Web/HtmlTagInputInteger.h
Server/Web/HtmlTagInputIntegerWithLabel.h
Server/Web/HtmlTagInputSlider.cpp
Server/Web/HtmlTagInputSlider.h
Server/Web/HtmlTagInputSliderLocoSpeed.cpp
Server/Web/HtmlTagInputSliderLocoSpeed.h
Server/Web/HtmlTagInputText.h
Server/Web/HtmlTagInputTextWithLabel.h
Server/Web/HtmlTagLabel.h
Server/Web/HtmlTagLayoutItem.cpp
Server/Web/HtmlTagLayoutItem.h
Server/Web/HtmlTagRoute.cpp
Server/Web/HtmlTagRoute.h
Server/Web/HtmlTagSelect.cpp
Server/Web/HtmlTagSelect.h
Server/Web/HtmlTagSelectMultiple.cpp
Server/Web/HtmlTagSelectMultiple.h
Server/Web/HtmlTagSelectMultipleWithLabel.cpp
Server/Web/HtmlTagSelectMultipleWithLabel.h
Server/Web/HtmlTagSelectOrientation.h
Server/Web/HtmlTagSelectOrientationWithLabel.h
Server/Web/HtmlTagSelectWithLabel.cpp
Server/Web/HtmlTagSelectWithLabel.h
Server/Web/HtmlTagSignal.cpp
Server/Web/HtmlTagSignal.h
Server/Web/HtmlTagSwitch.cpp
Server/Web/HtmlTagSwitch.h
Server/Web/HtmlTagText.cpp
Server/Web/HtmlTagText.h
Server/Web/HtmlTagTrack.cpp
Server/Web/HtmlTagTrack.h
Server/Web/Response.cpp
Server/Web/Response.h
Server/Web/ResponseCsv.cpp
Server/Web/ResponseCsv.h
Server/Web/ResponseHtml.cpp
Server/Web/ResponseHtml.h
Server/Web/ResponseHtmlFull.cpp
Server/Web/ResponseHtmlFull.h
Server/Web/ResponseHtmlNotFound.cpp
Server/Web/ResponseHtmlNotFound.h
Server/Web/ResponseHtmlNotImplemented.cpp
Server/Web/ResponseHtmlNotImplemented.h
Server/Web/WebClientAccessory.cpp
Server/Web/WebClientAccessory.h
Server/Web/WebClientBase.h
Server/Web/WebClientCluster.cpp
Server/Web/WebClientCluster.h
Server/Web/WebClientCommands.h
Server/Web/WebClientControl.cpp
Server/Web/WebClientControl.h
Server/Web/WebClientCounter.cpp
Server/Web/WebClientCounter.h
Server/Web/WebClientFeedback.cpp
Server/Web/WebClientFeedback.h
Server/Web/WebClientHtml.cpp
Server/Web/WebClientHtml.h
Server/Web/WebClientLayer.cpp
Server/Web/WebClientLayer.h
Server/Web/WebClientLoco.cpp
Server/Web/WebClientLoco.h
Server/Web/WebClientMultipleUnit.cpp
Server/Web/WebClientMultipleUnit.h
Server/Web/WebClientProgram.cpp
Server/Web/WebClientProgram.h
Server/Web/WebClientReply.h
Server/Web/WebClientRoute.cpp
Server/Web/WebClientRoute.h
Server/Web/WebClientSettings.cpp
Server/Web/WebClientSettings.h
Server/Web/WebClientSignal.cpp
Server/Web/WebClientSignal.h
Server/Web/WebClientStatic.cpp
Server/Web/WebClientStatic.h
Server/Web/WebClientSwitch.cpp
Server/Web/WebClientSwitch.h
Server/Web/WebClientText.cpp
Server/Web/WebClientText.h
Server/Web/WebClientTrack.cpp
Server/Web/WebClientTrack.h
Server/Web/WebServer.cpp
Server/Web/WebServer.h
Server/Z21/Z21Client.cpp
Server/Z21/Z21Client.h
Server/Z21/Z21Server.cpp
Server/Z21/Z21Server.h
Storage/Sqlite.cpp
Storage/Sqlite.h
Storage/StorageHandler.cpp
Storage/StorageHandler.h
Storage/StorageInterface.h
Storage/StorageParams.h
Storage/TransactionGuard.cpp
Storage/TransactionGuard.h
Utils/Integer.cpp
Utils/Integer.h
Utils/Network.cpp
Utils/Network.h
Utils/QrCode.cpp
Utils/QrCode.h
Utils/ThreadSafeQueue.h
Utils/Backtrace.cpp
Utils/Backtrace.h
Utils/Utils.cpp
Utils/Utils.h
${CMAKE_CURRENT_BINARY_DIR}/Version.cpp
Version.h
)

find_package(SQLite3)
if(NOT SQLite3_FOUND)
	message(FATAL_ERROR
		"SQLite3 (library and headers) not found. Please install the SQLite3 development package:\n"
		"  Cygwin:        libsqlite3-devel\n"
		"  Debian/Ubuntu: libsqlite3-dev\n"
		"  Fedora:        sqlite-devel\n"
		"  macOS (brew):  sqlite\n"
		"Or point CMake to it with -DSQLite3_INCLUDE_DIR=<dir> -DSQLite3_LIBRARY=<file>")
endif()
if(TARGET SQLite3::SQLite3)
	target_link_libraries(${PROJECT_NAME} PRIVATE SQLite3::SQLite3)
else()
	target_link_libraries(${PROJECT_NAME} PRIVATE SQLite::SQLite3)
endif()

find_package(ZLIB)
if(NOT ZLIB_FOUND)
	message(FATAL_ERROR
		"ZLIB (library and headers) not found. Please install the zlib development package:\n"
		"  Cygwin:        zlib-devel\n"
		"  Debian/Ubuntu: zlib1g-dev\n"
		"  Fedora:        zlib-devel\n"
		"Or point CMake to it with -DZLIB_ROOT=<dir>")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE ZLIB::ZLIB)

set(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_FLAGS_DEBUG "-O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -Wextra -pedantic -Werror")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads dl)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR})

# generate Version.cpp each time railcontrol is compiled
configure_file(Version.cpp.in Version.cpp @ONLY)
set(STAMP_FILE "${CMAKE_CURRENT_BINARY_DIR}/rebuild_version.stamp")
add_custom_target(rebuild_version ALL COMMAND ${CMAKE_COMMAND} -E touch "${STAMP_FILE}" BYPRODUCTS "${STAMP_FILE}" COMMENT "Forcing recompilation of Version.cpp")
set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/Version.cpp" PROPERTIES OBJECT_DEPENDS "${STAMP_FILE}")
add_dependencies(${PROJECT_NAME} rebuild_version)

# Option to install right into the source tree for development purposes
# Usage:
# $ cmake -B <build dir> -DINSTALL_IN_PLACE=1
# $ cmake --build <build dir> ...
# $ cmake --install <build dir>
#
# Default: Install to directories as defined by the GNUInstallDir module
option(INSTALL_IN_PLACE "Install into the source tree (For testing and development)" OFF)

if(INSTALL_IN_PLACE)
	set(CMAKE_INSTALL_PREFIX .)
	set(CMAKE_INSTALL_BINDIR .)
	set(CMAKE_INSTALL_SYSCONFDIR .)
	set(CMAKE_INSTALL_DOCDIR doc)
	target_compile_definitions(railcontrol PRIVATE HTML_DATA_PATH=\"./html\")
else()
	target_compile_definitions(railcontrol PRIVATE HTML_DATA_PATH=\"${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_DATADIR}/railcontrol/html\")
	install(DIRECTORY html DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/railcontrol)
endif()

install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES railcontrol.conf.dist TYPE SYSCONF RENAME railcontrol.conf)

include(CPack)

# Documentation
find_program(PANDOC_EXECUTABLE pandoc)
if(NOT PANDOC_EXECUTABLE)
	message(WARNING "pandoc not found!")
endif()

set(DOC_DE
	Documentation/de/index.md
	Documentation/de/supported_controls.md
	Documentation/de/support.md
	Documentation/de/install.md
	Documentation/de/start_stop.md
	Documentation/de/main_functions.md
	Documentation/de/general-settings.md
	Documentation/de/programmer.md
	Documentation/de/config-controls.md
	Documentation/de/supported_controls.md
	Documentation/de/control-cc-schnitte.md
	Documentation/de/control-twincenter.md
	Documentation/de/control-hsi88.md
	Documentation/de/control-cs2-tcp.md
	Documentation/de/control-cs2-udp.md
	Documentation/de/control-6051.md
	Documentation/de/control-opendcc-z1.md
	Documentation/de/control-z21.md
	Documentation/de/control-mastercontrol.md
	Documentation/de/control-mastercontrol2.md
	Documentation/de/control-redbox.md
	Documentation/de/control-intellibox.md
	Documentation/de/control-rs232-usb.md
	Documentation/de/config-locomotives.md
	Documentation/de/config-multipleunits.md
	Documentation/de/config-layers.md
	Documentation/de/config-tracks.md
	Documentation/de/config-groups.md
	Documentation/de/config-switches.md
	Documentation/de/config-signals.md
	Documentation/de/config-accessories.md
	Documentation/de/config-routes.md
	Documentation/de/config-feedbacks.md
	Documentation/de/config-texts.md
	Documentation/de/config-counter.md
	Documentation/de/automatic.md
	Documentation/de/support.md
	Documentation/de/legal_notice.md
)

set(DOCDATA_DE
	${PROJECT_SOURCE_DIR}/Documentation/de/accessoryedit_main_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/accessoryedit_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/config_layers_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/counter_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/counter_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/cs2_config_can_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/cs2_config_ip_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/cs2_tcp_config_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/cs2_udp_config_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/feedback_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/feedback_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/groups_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/groups_tracks_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/locomotives_automode_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/locomotives_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/locomotives_functions_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/multipleunits_automode_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/multipleunits_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/multipleunits_functions_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/multipleunits_multipleunits_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/routes_atlock_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/routes_atunlock_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/routes_automode_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/routes_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/routes_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_accessory_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_automode_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_database_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_feedback_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/settings_startup_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/signaledit_addresses_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/signaledit_main_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/signaledit_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/switchedit_main_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/switchedit_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/texts_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/texts_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/tracks_automode_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/tracks_basics_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/tracks_feedbacks_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/track_signals_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/tracks_position_de.png
	${PROJECT_SOURCE_DIR}/Documentation/de/virtual_config_de.png
)

set(DOC_EN
	Documentation/en/index.md
	Documentation/en/supported_controls.md
	Documentation/en/support.md
	Documentation/en/install.md
	Documentation/en/start_stop.md
	Documentation/en/main_functions.md
	Documentation/en/general-settings.md
	Documentation/en/programmer.md
	Documentation/en/config-controls.md
	Documentation/en/supported_controls.md
	Documentation/en/control-cc-schnitte.md
	Documentation/en/control-twincenter.md
	Documentation/en/control-hsi88.md
	Documentation/en/control-cs2-tcp.md
	Documentation/en/control-cs2-udp.md
	Documentation/en/control-6051.md
	Documentation/en/control-opendcc-z1.md
	Documentation/en/control-z21.md
	Documentation/en/control-mastercontrol.md
	Documentation/en/control-mastercontrol2.md
	Documentation/en/control-redbox.md
	Documentation/en/control-intellibox.md
	Documentation/en/control-rs232-usb.md
	Documentation/en/config-locomotives.md
	Documentation/en/config-multipleunits.md
	Documentation/en/config-layers.md
	Documentation/en/config-tracks.md
	Documentation/en/config-groups.md
	Documentation/en/config-switches.md
	Documentation/en/config-signals.md
	Documentation/en/config-accessories.md
	Documentation/en/config-routes.md
	Documentation/en/config-feedbacks.md
	Documentation/en/config-texts.md
	Documentation/en/config-counter.md
	Documentation/en/automatic.md
	Documentation/en/support.md
	Documentation/en/legal_notice.md
)
set(DOCDATA_EN
	${PROJECT_SOURCE_DIR}/Documentation/en/accessoryedit_main_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/accessoryedit_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/config_layers_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/counter_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/counter_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/cs2_tcp_config_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/cs2_udp_config_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/feedback_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/feedback_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/groups_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/groups_tracks_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/locomotives_automode_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/locomotives_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/locomotives_functions_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/multipleunits_automode_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/multipleunits_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/multipleunits_functions_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/multipleunits_multipleunits_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/routes_atlock_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/routes_atunlock_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/routes_automode_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/routes_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/routes_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_accessory_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_automode_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_database_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_feedback_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/settings_startup_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/signaledit_addresses_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/signaledit_main_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/signaledit_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/switchedit_main_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/switchedit_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/texts_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/texts_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/tracks_automode_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/tracks_basics_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/tracks_feedbacks_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/track_signals_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/tracks_position_en.png
	${PROJECT_SOURCE_DIR}/Documentation/en/virtual_config_en.png
)

set(DOC_ES
	Documentation/es/index.md
	Documentation/es/supported_controls.md
	Documentation/es/support.md
	Documentation/es/install.md
	Documentation/es/start_stop.md
	Documentation/es/main_functions.md
	Documentation/es/general-settings.md
	Documentation/es/programmer.md
	Documentation/es/config-controls.md
	Documentation/es/supported_controls.md
	Documentation/es/control-cc-schnitte.md
	Documentation/es/control-twincenter.md
	Documentation/es/control-hsi88.md
	Documentation/es/control-cs2-tcp.md
	Documentation/es/control-cs2-udp.md
	Documentation/es/control-6051.md
	Documentation/es/control-opendcc-z1.md
	Documentation/es/control-z21.md
	Documentation/es/control-mastercontrol.md
	Documentation/es/control-mastercontrol2.md
	Documentation/es/control-redbox.md
	Documentation/es/control-intellibox.md
	Documentation/es/control-rs232-usb.md
	Documentation/es/config-locomotives.md
	Documentation/es/config-multipleunits.md
	Documentation/es/config-layers.md
	Documentation/es/config-tracks.md
	Documentation/es/config-groups.md
	Documentation/es/config-switches.md
	Documentation/es/config-signals.md
	Documentation/es/config-accessories.md
	Documentation/es/config-routes.md
	Documentation/es/config-feedbacks.md
	Documentation/es/config-texts.md
	Documentation/es/config-counter.md
	Documentation/es/automatic.md
	Documentation/es/support.md
	Documentation/es/legal_notice.md
)
set(DOCDATA_ES
	${PROJECT_SOURCE_DIR}/Documentation/es/accessoryedit_main_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/accessoryedit_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/config_layers_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/counter_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/counter_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/cs2_tcp_config_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/cs2_udp_config_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/feedback_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/feedback_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/groups_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/groups_tracks_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/locomotives_automode_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/locomotives_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/locomotives_functions_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/multipleunits_automode_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/multipleunits_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/multipleunits_functions_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/multipleunits_multipleunits_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/routes_atlock_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/routes_atunlock_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/routes_automode_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/routes_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/routes_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_accessory_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_automode_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_database_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_feedback_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/settings_startup_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/signaledit_addresses_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/signaledit_main_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/signaledit_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/switchedit_main_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/switchedit_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/texts_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/texts_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/tracks_automode_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/tracks_basics_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/tracks_feedbacks_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/track_signals_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/tracks_position_es.png
	${PROJECT_SOURCE_DIR}/Documentation/es/virtual_config_es.png
)

set(DOCDATA
	${PROJECT_SOURCE_DIR}/Documentation/index.html
	${PROJECT_SOURCE_DIR}/Documentation/menu_accessory.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_booster.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_control.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_counter.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_feedback.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_fullscreen.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_group.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_layer.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_loco.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_menu.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_multipleunit.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_program.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_quit.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_route.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_settings.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_signalgreen.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_signal.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_signalred.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_stop.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_switch.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_text.png
	${PROJECT_SOURCE_DIR}/Documentation/menu_track.png
	${PROJECT_SOURCE_DIR}/Documentation/style.css
)

set(OUTPUT_HTML ${CMAKE_BINARY_DIR}/doc)
set(OUTPUT_HTML_DE ${OUTPUT_HTML}/de)
set(OUTPUT_HTML_DE_INDEX ${OUTPUT_HTML_DE}/index.html)
set(OUTPUT_HTML_EN ${OUTPUT_HTML}/en)
set(OUTPUT_HTML_EN_INDEX ${OUTPUT_HTML_EN}/index.html)
set(OUTPUT_HTML_ES ${OUTPUT_HTML}/es)
set(OUTPUT_HTML_ES_INDEX ${OUTPUT_HTML_ES}/index.html)

file(RELATIVE_PATH OUTPUT_HTML_DE_INDEX_PANDOC ${CMAKE_SOURCE_DIR} ${OUTPUT_HTML_DE_INDEX})
file(RELATIVE_PATH OUTPUT_HTML_EN_INDEX_PANDOC ${CMAKE_SOURCE_DIR} ${OUTPUT_HTML_EN_INDEX})
file(RELATIVE_PATH OUTPUT_HTML_ES_INDEX_PANDOC ${CMAKE_SOURCE_DIR} ${OUTPUT_HTML_ES_INDEX})

set(PANDOC_OPTS --toc --toc-depth=2
	--standalone
	--css=../style.css
	--template=Documentation/template.html)

add_custom_target(docdata
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_DE}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_EN}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_ES}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${DOCDATA} ${OUTPUT_HTML}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${DOCDATA_DE} ${OUTPUT_HTML_DE}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${DOCDATA_EN} ${OUTPUT_HTML_EN}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${DOCDATA_ES} ${OUTPUT_HTML_ES}
	COMMENT "Copying HTML documentation assets"
	VERBATIM
)

add_custom_command(
	OUTPUT ${OUTPUT_HTML_DE_INDEX}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_DE}
	COMMAND ${PANDOC_EXECUTABLE} ${PANDOC_OPTS}
		--metadata-file=Documentation/de/metadata.yaml
		--output=${OUTPUT_HTML_DE_INDEX_PANDOC} ${DOC_DE}
	DEPENDS ${DOC_DE}
		Documentation/de/metadata.yaml
		Documentation/template.html
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	COMMENT "Generating German HTML documentation"
	VERBATIM
)

add_custom_command(
	OUTPUT ${OUTPUT_HTML_EN_INDEX}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_EN}
	COMMAND ${PANDOC_EXECUTABLE} ${PANDOC_OPTS}
		--metadata-file=Documentation/en/metadata.yaml
		--output=${OUTPUT_HTML_EN_INDEX_PANDOC} ${DOC_EN}
	DEPENDS ${DOC_EN}
		Documentation/en/metadata.yaml
		Documentation/template.html
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	COMMENT "Generating English HTML documentation"
	VERBATIM
)

add_custom_command(
	OUTPUT ${OUTPUT_HTML_ES_INDEX}
	COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_HTML_ES}
	COMMAND ${PANDOC_EXECUTABLE} ${PANDOC_OPTS}
		--metadata-file=Documentation/es/metadata.yaml
		--output=${OUTPUT_HTML_ES_INDEX_PANDOC} ${DOC_ES}
	DEPENDS ${DOC_ES}
		Documentation/es/metadata.yaml
		Documentation/template.html
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	COMMENT "Generating Spanish HTML documentation"
	VERBATIM
)

if(PANDOC_EXECUTABLE)
	install(DIRECTORY ${OUTPUT_HTML}/ DESTINATION ${CMAKE_INSTALL_DOCDIR}/html OPTIONAL)
	add_custom_target(doc
		DEPENDS docdata
			${OUTPUT_HTML_DE_INDEX}
			${OUTPUT_HTML_EN_INDEX}
			${OUTPUT_HTML_ES_INDEX}
	)
endif()

include(CTest)
add_test(NAME pytest COMMAND pytest -vv ${CMAKE_SOURCE_DIR}/tests)
