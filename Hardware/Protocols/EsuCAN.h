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
#include <mutex>
#include <set>
#include <utility>

#include "DataModel/AccessoryConfig.h"
#include "DataModel/FeedbackConfig.h"
#include "DataModel/LocoConfig.h"
#include "Hardware/Capabilities.h"
#include "Hardware/AccessoryCache.h"
#include "Hardware/FeedbackCache.h"
#include "Hardware/HardwareInterface.h"
#include "Hardware/HardwareParams.h"
#include "Hardware/LocoCache.h"
#include "Network/TcpClient.h"

namespace Hardware
{
	namespace Protocols
	{
		class EsuCAN: protected HardwareInterface
		{
			public:
				EsuCAN() = delete;
				EsuCAN(const EsuCAN&) = delete;
				EsuCAN& operator=(const EsuCAN&) = delete;

				EsuCAN(const HardwareParams* params, const std::string& controlName);

				virtual ~EsuCAN();

				void Start() override;

				inline Hardware::Capabilities GetCapabilities() const override
				{
					return Hardware::CapabilityLoco
						| Hardware::CapabilityAccessory
						| Hardware::CapabilityFeedback
						| Hardware::CapabilityLocoDatabase
						| Hardware::CapabilityAccessoryDatabase
						| Hardware::CapabilityFeedbackDatabase
					;
				}

				void GetLocoProtocols(std::vector<Protocol>& protocols) const override
				{
					protocols.push_back(ProtocolMM1);
					protocols.push_back(ProtocolMM15);
					protocols.push_back(ProtocolMM2);
					protocols.push_back(ProtocolMFX);
					protocols.push_back(ProtocolDCC14);
					protocols.push_back(ProtocolDCC28);
					protocols.push_back(ProtocolDCC128);
					protocols.push_back(ProtocolSX1);
					protocols.push_back(ProtocolMMFX);
					protocols.push_back(ProtocolLGB);
				}

				bool LocoProtocolSupported(Protocol protocol) const override
				{
					return ((protocol == ProtocolMM1)
						|| (protocol == ProtocolMM15)
						|| (protocol == ProtocolMM2)
						|| (protocol == ProtocolMFX)
						|| (protocol == ProtocolDCC14)
						|| (protocol == ProtocolDCC28)
						|| (protocol == ProtocolDCC128)
						|| (protocol == ProtocolSX1)
						|| (protocol == ProtocolMMFX)
						|| (protocol == ProtocolLGB));
				}

				void GetAccessoryProtocols(std::vector<Protocol>& protocols) const override
				{
					protocols.push_back(ProtocolMM);
					protocols.push_back(ProtocolDCC);
					protocols.push_back(ProtocolVIRT);
				}

				bool AccessoryProtocolSupported(Protocol protocol) const override
				{
					return ((protocol == ProtocolMM)
						|| (protocol == ProtocolDCC)
						|| (protocol == ProtocolVIRT));
				}

				static void GetArgumentTypesAndHint(std::map<unsigned char, ArgumentType>& argumentTypes,
				    std::string& hint)
				{
					argumentTypes[1] = ArgumentTypeIpAddress;
					hint = Languages::GetText(Languages::TextHintEcos);
				}

				void Booster(const BoosterState status) override
				{
					Send(status == BoosterStateGo ? "set(1,go)\n" : "set(1,stop)\n");
				}

				void LocoSpeed(const Protocol protocol, const Address address, const Speed speed) override;
				void LocoOrientation(const Protocol protocol, const Address address, const Orientation orientation)
				    override;

				void LocoFunctionState(const Protocol protocol,
				    const Address address,
				    const DataModel::LocoFunctionNr function,
				    const DataModel::LocoFunctionState on) override;

				void Accessory(const Protocol protocol,
					const Address address,
					const DataModel::AccessoryState state,
					const bool on,
					const DataModel::AccessoryPulseDuration duration) override;

				inline virtual const std::map<std::string, Hardware::LocoCacheEntry>& GetLocoDatabase() const override
				{
					return locoCache.GetAll();
				}

				inline virtual DataModel::LocoConfig GetLocoByMatchKey(const std::string& matchKey) const override
				{
					return DataModel::LocoConfig(locoCache.Get(matchKey));
				}

				inline virtual void SetLocoIdOfMatchKey(const LocoID locoId, const std::string& matchKey) override
				{
					locoCache.SetLocoId(locoId, matchKey);
				}

				inline virtual const std::map<std::string, Hardware::AccessoryCacheEntry>& GetAccessoryDatabase() const override
				{
					return accessoryCache.GetAll();
				}

				inline virtual DataModel::AccessoryConfig GetAccessoryByMatchKey(const std::string& matchKey) const override
				{
					return DataModel::AccessoryConfig(accessoryCache.Get(matchKey));
				}

				inline virtual void SetAccessoryIdentifierOfMatchKey(const DataModel::ObjectIdentifier objectIdentifier, const std::string& matchKey) override
				{
					accessoryCache.SetObjectIdentifier(objectIdentifier, matchKey);
				}

				inline virtual const std::map<std::string, Hardware::FeedbackCacheEntry>& GetFeedbackDatabase() const override
				{
					return feedbackCache.GetAll();
				}

				inline virtual DataModel::FeedbackConfig GetFeedbackByMatchKey(const std::string& matchKey) const override
				{
					return DataModel::FeedbackConfig(feedbackCache.Get(matchKey));
				}

				inline virtual void SetFeedbackIdOfMatchKey(const FeedbackID feedbackId, const std::string& matchKey) override
				{
					feedbackCache.SetFeedbackId(feedbackId, matchKey);
				}

				static const char* const CommandActivateBoosterUpdates;
				static const char* const CommandQueryLocos;
				static const char* const CommandQueryAccessories;
				static const char* const CommandQueryFeedbacks;

			private:
				static const unsigned short MaxMessageSize = 1024;
				static const unsigned short EsuCANPort = 15471;

				void Send(const char* data);
				void Receiver();
				bool ReadLine();
				bool ReadLineInBlock();
				void ParseBlock(void (EsuCAN::*lineParser)());
				void Parser();
				void ParseReply();
				void ParseQueryLocos();
				void ParseQueryAccessories();
				void ParseQueryFeedbacks();
				void ParseLocoData();
				void ParseAccessoryData();
				void ParseFeedbackData();

				void ParseEvent();
				void ParseEventLine();
				void ParseBoosterEvent();
				void ParseLocoEvent(int loco);
				void ParseLocoEventOption(const int loco, const std::string& option, const std::string& value);
				void ParseLocoFunctionDescription(const int loco, const std::string& value);
				void ParseLocoFunctionIcon(const int loco, const std::string& value);
				void SendQueryLocoFunctions(const int locoId);
				void ParseAccessoryEvent(int accessory);
				void ParseAccessoryEventOption(const int accessory, const std::string& option, const std::string& stringValue);
				void ParseFeedbackEvent(int feedback);
				void CheckFeedbackDiff(unsigned int module, uint8_t data);

				void ParseOption(std::string& option, std::string& value);
				void ParseOptionInt(std::string& option, int& value);
				void ParseOptionHex(std::string& option, int& value);
				void ParseEndLine();
				std::string ReadUntilChar(const char c);
				std::string ReadUntilLineEnd();
				std::string ReadQuotedString();

				inline void SendActivateBoosterUpdates()
				{
					Send(CommandActivateBoosterUpdates);
				}

				inline void SendQueryLocos()
				{
					Send(CommandQueryLocos);
				}

				inline void SendQueryAccessories()
				{
					Send(CommandQueryAccessories);
				}

				inline void SendQueryFeedbacks()
				{
					Send(CommandQueryFeedbacks);
				}

				inline void SendActivateUpdates(const int id)
				{
					std::string command = "request(" + std::to_string(id) + ",view)\n";
					Send(command.c_str());
				}

				inline void SendRequestControl(const int id)
				{
					std::string command = "request(" + std::to_string(id) + ",control,force)\n";
					Send(command.c_str());
				}

				inline void SendReleaseControl(const int id)
				{
					std::string command = "release(" + std::to_string(id) + ",control)\n";
					Send(command.c_str());
				}

				void RequestLocoControl(const int locoId);
				void LocoControlLost(const int locoId);
				void ReleaseAllLocoControls();

				static const int ObjectIdNone = 0;

				// key of an ECoS object on the RailControl side
				typedef std::pair<Protocol,Address> ProtocolAddress;

				static void SetMapping(std::map<ProtocolAddress,int>& protocolAddressToObjectId,
					std::map<int,ProtocolAddress>& objectIdToProtocolAddress,
					const int objectId,
					const Protocol protocol,
					const Address address);

				static int GetObjectId(const std::map<ProtocolAddress,int>& protocolAddressToObjectId,
					const Protocol protocol,
					const Address address);

				static ProtocolAddress GetProtocolAddress(const std::map<int,ProtocolAddress>& objectIdToProtocolAddress,
					const int objectId);

				// mfx locos have no address in the ECoS (always 0), so the ECoS object ID is used as address
				static inline Address LocoAddress(const int objectId, const Protocol protocol, const Address address)
				{
					if ((protocol == ProtocolMFX) && (address == AddressNone))
					{
						return static_cast<Address>(objectId);
					}
					return address;
				}

				inline void SetLocoMapping(const int objectId, const Protocol protocol, const Address address)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					SetMapping(locoProtocolAddressToObjectId, locoObjectIdToProtocolAddress, objectId, protocol,
						LocoAddress(objectId, protocol, address));
				}

				inline void SetLocoAddress(const int objectId, const Address address)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					const ProtocolAddress old = GetProtocolAddress(locoObjectIdToProtocolAddress, objectId);
					SetMapping(locoProtocolAddressToObjectId, locoObjectIdToProtocolAddress, objectId, old.first,
						LocoAddress(objectId, old.first, address));
				}

				inline void SetLocoProtocol(const int objectId, const Protocol protocol)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					const ProtocolAddress old = GetProtocolAddress(locoObjectIdToProtocolAddress, objectId);
					// an address substituted by the object ID is not a real address of the loco
					const Address oldAddress = (((old.first == ProtocolMFX) && (old.second == static_cast<Address>(objectId)))
						? AddressNone
						: old.second);
					SetMapping(locoProtocolAddressToObjectId, locoObjectIdToProtocolAddress, objectId, protocol,
						LocoAddress(objectId, protocol, oldAddress));
				}

				int GetLocoObjectId(const Protocol protocol, const Address address);

				inline ProtocolAddress GetLocoProtocolAddress(const int objectId)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					return GetProtocolAddress(locoObjectIdToProtocolAddress, objectId);
				}

				inline void SetAccessoryMapping(const int objectId, const Protocol protocol, const Address address)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					SetMapping(accessoryProtocolAddressToObjectId, accessoryObjectIdToProtocolAddress, objectId, protocol, address);
				}

				inline void SetAccessoryAddress(const int objectId, const Address address)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					const ProtocolAddress old = GetProtocolAddress(accessoryObjectIdToProtocolAddress, objectId);
					SetMapping(accessoryProtocolAddressToObjectId, accessoryObjectIdToProtocolAddress, objectId, old.first, address);
				}

				inline void SetAccessoryProtocol(const int objectId, const Protocol protocol)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					const ProtocolAddress old = GetProtocolAddress(accessoryObjectIdToProtocolAddress, objectId);
					SetMapping(accessoryProtocolAddressToObjectId, accessoryObjectIdToProtocolAddress, objectId, protocol, old.second);
				}

				int GetAccessoryObjectId(const Protocol protocol, const Address address);

				inline ProtocolAddress GetAccessoryProtocolAddress(const int objectId)
				{
					std::lock_guard<std::mutex> lock(objectMappingMutex);
					return GetProtocolAddress(accessoryObjectIdToProtocolAddress, objectId);
				}

				static Protocol EcosLocoProtocolToProtocol(const std::string& ecosProtocol);
				static Protocol EcosAccessoryProtocolToProtocol(const std::string& ecosProtocol);

				inline bool IsInLine(const size_t position) const
				{
					return ((readBufferLength > 0) && (position < static_cast<size_t>(readBufferLength)));
				}

				inline char GetChar(const size_t offset = 0) const
				{
					const size_t position = readBufferPosition + offset;
					if (!IsInLine(position))
					{
						return 0;
					}
					return readBuffer[position];
				}

				inline char ReadAndConsumeChar()
				{
					if (!IsInLine(readBufferPosition))
					{
						return 0;
					}
					return readBuffer[readBufferPosition++];
				}

				inline bool CheckAndConsumeChar(const char charToCheck)
				{
					if (!IsInLine(readBufferPosition))
					{
						return false;
					}
					return charToCheck == readBuffer[readBufferPosition++];
				}

				inline bool CheckChar(const char charToCheck)
				{
					if (!IsInLine(readBufferPosition))
					{
						return false;
					}
					return charToCheck == readBuffer[readBufferPosition];
				}

				bool SkipOptionalChar(const char charToSkip);

				inline void SkipWhiteSpace()
				{
					while (SkipOptionalChar(' '));
				}

				bool Compare(const char* reference, const size_t size) const;
				bool CompareAndConsume(const char* reference, const size_t size);
				bool IsNumber() const;
				int ParseInt();

				inline bool CheckGraterThenAtLineEnd()
				{
					SkipWhiteSpace();
					if (!CheckAndConsumeChar('>'))
					{
						return false;
					}
					SkipWhiteSpace();
					return !IsInLine(readBufferPosition);
				}

				volatile bool run;
				std::thread receiverThread;

				Network::TcpConnection tcp;

				unsigned char readBuffer[MaxMessageSize];
				ssize_t readBufferLength;
				size_t readBufferPosition;

				static const unsigned int MaxFeedbackModules = 128;
				uint8_t feedbackMemory[MaxFeedbackModules];

				std::mutex controlledLocosMutex;
				std::set<int> controlledLocos;

				std::mutex objectMappingMutex;
				std::map<ProtocolAddress,int> locoProtocolAddressToObjectId;
				std::map<int,ProtocolAddress> locoObjectIdToProtocolAddress;
				std::map<ProtocolAddress,int> accessoryProtocolAddressToObjectId;
				std::map<int,ProtocolAddress> accessoryObjectIdToProtocolAddress;

				LocoCache locoCache;
				AccessoryCache accessoryCache;
				FeedbackCache feedbackCache;

				static const int MinLocoId = 1000;
				// the ECoS knows the functions F0 - F28
				static const DataModel::LocoFunctionNr MaxEcosLocoFunction = 28;
				static const int MinAccessoryId = 20000;
				static const int MinFeedbackModuleId = 100;
				// every ECoS feedback module has 16 ports and uses 2 bytes of feedbackMemory
				static const int MaxFeedbackModuleId = MinFeedbackModuleId + (MaxFeedbackModules / 2) - 1;
				static const int OffsetFeedbackModuleAddress = 99;
		};
	} // namespace
} // namespace
