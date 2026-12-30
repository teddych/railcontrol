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

#include <deque>
#include <cstring>

#include "DataModel/AccessoryBase.h"
#include "Hardware/HardwareInterface.h"
#include "Hardware/HardwareParams.h"
#include "Hardware/Protocols/EsuCAN.h"
#include "Utils/Integer.h"

using std::deque;
using std::string;
using std::strlen;
using std::to_string;

namespace Hardware
{
	namespace Protocols
	{
		const char* const EsuCAN::CommandActivateBoosterUpdates = "request(1,view)\n";
		const char* const EsuCAN::CommandQueryLocos = "queryObjects(10,protocol,addr,name)\n";
		const char* const EsuCAN::CommandQueryAccessories = "queryObjects(11,protocol,addr,name1,name2,name3)\n";
		const char* const EsuCAN::CommandQueryFeedbacks = "queryObjects(26,ports)\n";

		EsuCAN::EsuCAN(const HardwareParams* params, const std::string& controlName)
		:	HardwareInterface(params->GetManager(),
			params->GetControlID(),
				controlName + " / " + params->GetName() + " at IP " + params->GetArg1(),
				params->GetName()),
			run(false),
			tcp(Network::TcpClient::GetTcpClientConnection(logger, params->GetArg1(), EsuCANPort)),
			readBufferLength(0),
			readBufferPosition(0),
			locoCache(params->GetControlID(), params->GetManager()),
			accessoryCache(params->GetControlID(), params->GetManager()),
			feedbackCache(params->GetControlID(), params->GetManager())
		{
			logger->Info(Languages::TextStarting, GetFullName());
			std::memset(feedbackMemory, 0, MaxFeedbackModules);
			// run must be set before the thread starts, otherwise the destructor could reset it too early
			run = true;
			receiverThread = std::thread(&Hardware::Protocols::EsuCAN::Receiver, this);
			if (!tcp.IsConnected())
			{
				SetCommunicationError();
				return;
			}
		}

		void EsuCAN::Start()
		{
			if (!tcp.IsConnected())
			{
				return;
			}
			SendActivateBoosterUpdates();
			SendQueryLocos();
			SendQueryAccessories();
			SendQueryFeedbacks();
		}

		EsuCAN::~EsuCAN()
		{
			ReleaseAllLocoControls();
			run = false;
			receiverThread.join();
			logger->Info(Languages::TextTerminatingSenderSocket);
		}

		void EsuCAN::LocoSpeed(const Protocol protocol,
			const Address address,
			const Speed speed)
		{
			const int locoId = GetLocoObjectId(protocol, address);
			if (locoId == ObjectIdNone)
			{
				return;
			}
			RequestLocoControl(locoId);
			const string command = "set(" + to_string(locoId) + ",speed[" + to_string(speed >> 3) + "])\n";
			Send(command.c_str());
		}

		void EsuCAN::LocoOrientation(const Protocol protocol,
			const Address address,
		    const Orientation orientation)
		{
			const int locoId = GetLocoObjectId(protocol, address);
			if (locoId == ObjectIdNone)
			{
				return;
			}
			RequestLocoControl(locoId);
			const string command = "set(" + to_string(locoId) + ",dir[" + (orientation == OrientationRight ? "0" : "1") + "])\n";
			Send(command.c_str());
		}

		void EsuCAN::LocoFunctionState(const Protocol protocol,
		    const Address address,
		    const DataModel::LocoFunctionNr function,
		    const DataModel::LocoFunctionState on)
		{
			const int locoId = GetLocoObjectId(protocol, address);
			if (locoId == ObjectIdNone)
			{
				return;
			}
			RequestLocoControl(locoId);
			const string command = "set(" + to_string(locoId) + ",func[" + to_string(function) + "," + (on == DataModel::LocoFunctionStateOn ? "1" : "0") + "])\n";
			Send(command.c_str());
		}

		void EsuCAN::Accessory(const Protocol protocol,
			const Address address,
			const DataModel::AccessoryState state,
			const bool on,
			__attribute__((unused)) const DataModel::AccessoryPulseDuration duration)
		{
			if (!on)
			{
				return;
			}
			const int accessoryId = GetAccessoryObjectId(protocol, address);
			if (accessoryId == ObjectIdNone)
			{
				return;
			}
			// accessories are always switched by their ECoS object ID
			const string command = "set(" + to_string(accessoryId) + ",state["
				+ (state == DataModel::AccessoryStateOn ? "0" : "1") + "])\n";
			Send(command.c_str());
		}

		Protocol EsuCAN::EcosLocoProtocolToProtocol(const string& ecosProtocol)
		{
			// ECoS loco protocols: MM14, MM27, MM28, MMFKT, MFX, DCC14, DCC28, DCC128, SX32, LGB, ...
			if (ecosProtocol.compare("MM14") == 0)
			{
				return ProtocolMM1;
			}
			if (ecosProtocol.compare("MM27") == 0)
			{
				return ProtocolMM15;
			}
			if (ecosProtocol.compare("MM28") == 0)
			{
				return ProtocolMM2;
			}
			if (ecosProtocol.compare("MFX") == 0)
			{
				return ProtocolMFX;
			}
			if (ecosProtocol.compare("DCC14") == 0)
			{
				return ProtocolDCC14;
			}
			if (ecosProtocol.compare("DCC28") == 0)
			{
				return ProtocolDCC28;
			}
			if (ecosProtocol.compare("DCC128") == 0)
			{
				return ProtocolDCC128;
			}
			if (ecosProtocol.compare("SX32") == 0)
			{
				return ProtocolSX1;
			}
			if (ecosProtocol.compare("MMFKT") == 0)
			{
				return ProtocolMMFX;
			}
			if (ecosProtocol.compare("LGB14") == 0)
			{
				return ProtocolLGB;
			}
			// protocol unknown to RailControl: loco can not be controlled
			return ProtocolNone;
		}

		Protocol EsuCAN::EcosAccessoryProtocolToProtocol(const string& ecosProtocol)
		{
			// ECoS accessory protocols: MOT, DCC, NONE
			if (ecosProtocol.compare("MOT") == 0)
			{
				return ProtocolMM;
			}
			if (ecosProtocol.compare("DCC") == 0)
			{
				return ProtocolDCC;
			}
			if (ecosProtocol.compare("NONE") == 0)
			{
				return ProtocolVIRT;
			}
			// protocol unknown to RailControl: accessory can not be controlled
			return ProtocolNone;
		}

		int EsuCAN::GetLocoObjectId(const Protocol protocol, const Address address)
		{
			int locoId;
			{
				std::lock_guard<std::mutex> lock(objectMappingMutex);
				locoId = GetObjectId(locoProtocolAddressToObjectId, protocol, address);
			}
			if (locoId == ObjectIdNone)
			{
				logger->Warning(Languages::TextLocoControlProtocolAddressDoesNotExist,
					controlID, Utils::Utils::ProtocolToString(protocol), address);
			}
			return locoId;
		}

		int EsuCAN::GetAccessoryObjectId(const Protocol protocol, const Address address)
		{
			int accessoryId;
			{
				std::lock_guard<std::mutex> lock(objectMappingMutex);
				accessoryId = GetObjectId(accessoryProtocolAddressToObjectId, protocol, address);
			}
			if (accessoryId == ObjectIdNone)
			{
				logger->Warning(Languages::TextAccessoryControlProtocolAddressDoesNotExist,
					controlID, Utils::Utils::ProtocolToString(protocol), address);
			}
			return accessoryId;
		}

		void EsuCAN::SetMapping(std::map<ProtocolAddress,int>& protocolAddressToObjectId,
			std::map<int,ProtocolAddress>& objectIdToProtocolAddress,
			const int objectId,
			const Protocol protocol,
			const Address address)
		{
			std::map<int,ProtocolAddress>::iterator oldEntry = objectIdToProtocolAddress.find(objectId);
			if (oldEntry != objectIdToProtocolAddress.end())
			{
				std::map<ProtocolAddress,int>::iterator oldObject = protocolAddressToObjectId.find(oldEntry->second);
				if ((oldObject != protocolAddressToObjectId.end()) && (oldObject->second == objectId))
				{
					protocolAddressToObjectId.erase(oldObject);
				}
			}
			// protocol and address are remembered even if incomplete, because they can arrive in separate events
			const ProtocolAddress key(protocol, address);
			objectIdToProtocolAddress[objectId] = key;
			if ((protocol == ProtocolNone) || (address == AddressNone))
			{
				return;
			}
			protocolAddressToObjectId[key] = objectId;
		}

		int EsuCAN::GetObjectId(const std::map<ProtocolAddress,int>& protocolAddressToObjectId,
			const Protocol protocol,
			const Address address)
		{
			std::map<ProtocolAddress,int>::const_iterator it = protocolAddressToObjectId.find(ProtocolAddress(protocol, address));
			return (it == protocolAddressToObjectId.end() ? ObjectIdNone : it->second);
		}

		EsuCAN::ProtocolAddress EsuCAN::GetProtocolAddress(const std::map<int,ProtocolAddress>& objectIdToProtocolAddress,
			const int objectId)
		{
			std::map<int,ProtocolAddress>::const_iterator it = objectIdToProtocolAddress.find(objectId);
			return (it == objectIdToProtocolAddress.end() ? ProtocolAddress(ProtocolNone, AddressNone) : it->second);
		}

		void EsuCAN::Send(const char* data)
		{
			logger->HexOut(reinterpret_cast<const unsigned char*>(data), strlen(data));
			int ret = tcp.Send(data);
			if (ret < 0)
			{
				logger->Error(Languages::TextUnableToSendDataToControl);
				if (!tcp.IsConnected())
				{
					SetCommunicationError();
				}
			}
		}

		void EsuCAN::Receiver()
		{
			Utils::Utils::SetThreadName("EsuCAN");
			if (!tcp.IsConnected())
			{
				return;
			}
			logger->Info(Languages::TextReceiverThreadStarted);

			while (run)
			{
				const bool lineRead = ReadLine();

				if (run == false)
				{
					break;
				}

				if (!lineRead)
				{
					if (errno == ETIMEDOUT)
					{
						continue;
					}

					logger->Error(Languages::TextUnableToReceiveData);
					// the control will be restarted by the hardware handler
					SetCommunicationError();
					break;
				}

				Parser();
			}
			tcp.Terminate();
			logger->Info(Languages::TextTerminatingReceiverThread);
		}

		bool EsuCAN::ReadLine()
		{
			readBufferPosition = 0;
			readBufferLength = 0;
			bool overflow = false;
			while (true)
			{
				unsigned char c;
				const int dataLength = tcp.Receive(&c, 1);
				if (dataLength != 1)
				{
					readBufferPosition = 0;
					readBufferLength = 0;
					return false;
				}
				if (c == '\r')
				{
					continue;
				}
				if (c == '\n')
				{
					if ((readBufferPosition == 0) && (overflow == false))
					{
						// skip empty lines
						continue;
					}
					break;
				}
				if (readBufferPosition >= MaxMessageSize)
				{
					// line too long: discard the rest of the line
					overflow = true;
					continue;
				}
				readBuffer[readBufferPosition++] = c;
			}
			readBufferLength = readBufferPosition;
			readBufferPosition = 0;
			if (overflow)
			{
				logger->Error(Languages::TextInvalidDataReceived);
			}
			logger->HexIn(reinterpret_cast<unsigned char*>(readBuffer), readBufferLength);
			return true;
		}

		bool EsuCAN::ReadLineInBlock()
		{
			// inside a <REPLY> or <EVENT> block: wait for the next line as long as we are running
			while (run)
			{
				if (ReadLine())
				{
					return true;
				}
				if (errno != ETIMEDOUT)
				{
					return false;
				}
			}
			return false;
		}

		void EsuCAN::ParseBlock(void (EsuCAN::*lineParser)())
		{
			while (ReadLineInBlock())
			{
				if (GetChar() == '<')
				{
					ParseEndLine();
					return;
				}
				if (lineParser != nullptr)
				{
					(this->*lineParser)();
				}
			}
		}

		void EsuCAN::Parser()
		{
			if (!CheckAndConsumeChar('<'))
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			char type = ReadAndConsumeChar();
			switch (type)
			{
				case 'R':
					ParseReply();
					return;

				case 'E':
					ParseEvent();
					return;

				default:
					logger->Error(Languages::TextInvalidDataReceived);
					return;
			}
		}

		void EsuCAN::ParseReply()
		{
			if (CompareAndConsume("EPLY", 4) == false)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			SkipWhiteSpace();

			if (Compare(CommandQueryLocos, strlen(CommandQueryLocos) - 1))
			{
				ParseQueryLocos();
				return;
			}

			if (Compare(CommandQueryAccessories, strlen(CommandQueryAccessories) - 1))
			{
				ParseQueryAccessories();
				return;
			}

			if (Compare(CommandQueryFeedbacks, strlen(CommandQueryFeedbacks) - 1))
			{
				ParseQueryFeedbacks();
				return;
			}

			if (Compare("get(", 4))
			{
				// the lines of a get reply have the same format as the lines of an event
				ParseBlock(&EsuCAN::ParseEventLine);
				return;
			}

			ParseBlock(nullptr);
		}

		void EsuCAN::ParseQueryLocos()
		{
			ParseBlock(&EsuCAN::ParseLocoData);
		}

		void EsuCAN::ParseQueryAccessories()
		{
			ParseBlock(&EsuCAN::ParseAccessoryData);
		}

		void EsuCAN::ParseQueryFeedbacks()
		{
			ParseBlock(&EsuCAN::ParseFeedbackData);
		}

		void EsuCAN::ParseLocoData()
		{
			const int locoId = ParseInt();
			Address address = AddressNone;
			SendActivateUpdates(locoId);

			string name;
			string ecosProtocol;
			while (true)
			{
				string option;
				string value;
				ParseOption(option, value);
				if (option.size() == 0)
				{
					break;
				}

				if (option.compare("name") == 0)
				{
					name = value;
				}
				else if (option.compare("addr") == 0)
				{
					address = Utils::Integer::StringToInteger(value, AddressNone);
				}
				else if (option.compare("protocol") == 0)
				{
					ecosProtocol = value;
				}
			}

			const Protocol protocol = EcosLocoProtocolToProtocol(ecosProtocol);
			address = LocoAddress(locoId, protocol, address);
			// mapping is stored even for unknown protocols, a later protocol event can complete it
			SetLocoMapping(locoId, protocol, address);
			if (protocol == ProtocolNone)
			{
				// RailControl can not control this loco, so it is not offered for import
				return;
			}

			LocoCacheEntry cacheEntry(locoCache.GetControlId());
			cacheEntry.SetType(LocoTypeLoco);
			// the ECoS object ID is the unique key of the loco
			cacheEntry.SetMatchKey(locoId);
			cacheEntry.SetProtocol(protocol);
			cacheEntry.SetAddress(address);
			cacheEntry.SetName(name);
			locoCache.Save(cacheEntry);

			logger->Info(Languages::TextFoundLocoInEcosDatabase, address, name);

			SendQueryLocoFunctions(locoId);
		}

		void EsuCAN::SendQueryLocoFunctions(const int locoId)
		{
			// the replies are handled in ParseLocoFunctionDescription and ParseLocoFunctionIcon
			const string locoIdString = to_string(locoId);
			for (DataModel::LocoFunctionNr nr = 0; nr <= MaxEcosLocoFunction; ++nr)
			{
				const string nrString = to_string(nr);
				const string commandDesc = "get(" + locoIdString + ",funcdesc[" + nrString + "])\n";
				Send(commandDesc.c_str());
				const string commandIcon = "get(" + locoIdString + ",funcicon[" + nrString + "])\n";
				Send(commandIcon.c_str());
			}
		}

		void EsuCAN::ParseLocoFunctionDescription(const int loco, const string& value)
		{
			// format: funcdesc[nr,description] or funcdesc[nr,description,moment]
			// description 0 means that the function does not exist
			deque<string> valueList;
			Utils::Utils::SplitString(value, ",", valueList);
			if (valueList.size() < 2)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			const DataModel::LocoFunctionNr nr = Utils::Integer::StringToInteger(valueList[0], 0);
			const int description = Utils::Integer::StringToInteger(valueList[1], 0);
			const bool moment = ((valueList.size() >= 3) && (valueList[2].compare("moment") == 0));

			LocoCacheEntry* entry = locoCache.GetEntry(to_string(loco));
			if (!entry)
			{
				return;
			}

			if (description == 0)
			{
				entry->ClearFunction(nr);
				return;
			}

			DataModel::LocoFunctionIcon icon = entry->GetFunctionIcon(nr);
			if (icon == DataModel::LocoFunctionIconNone)
			{
				icon = DataModel::LocoFunctionIconDefault;
			}
			const DataModel::LocoFunctionType type = (moment ? DataModel::LocoFunctionTypeMoment : DataModel::LocoFunctionTypePermanent);
			entry->SetFunction(nr, type, icon, 0);
		}

		void EsuCAN::ParseLocoFunctionIcon(const int loco, const string& value)
		{
			// format: funcicon[nr,icon] or funcicon[nr,icon,category] or funcicon[nr,icon,category,moment]
			deque<string> valueList;
			Utils::Utils::SplitString(value, ",", valueList);
			if (valueList.size() < 2)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			const DataModel::LocoFunctionNr nr = Utils::Integer::StringToInteger(valueList[0], 0);

			LocoCacheEntry* entry = locoCache.GetEntry(to_string(loco));
			if (!entry)
			{
				return;
			}

			const DataModel::LocoFunctionType type = entry->GetFunctionType(nr);
			if (type == DataModel::LocoFunctionTypeNone)
			{
				// function does not exist
				return;
			}

			DataModel::LocoFunctionIcon icon = DataModel::LocoFunctionIconDefault;
			if (valueList.size() >= 3)
			{
				const string& category = valueList[2];
				if (category.compare("light") == 0)
				{
					icon = DataModel::LocoFunctionIconLight;
				}
				else if (category.compare("sound") == 0)
				{
					icon = DataModel::LocoFunctionIconSoundGeneral;
				}
			}
			entry->SetFunction(nr, type, icon, 0);
		}

		void EsuCAN::ParseAccessoryData()
		{
			const int accessoryId = ParseInt();
			Address address = AddressNone;
			SendActivateUpdates(accessoryId);

			string name;
			string name2;
			string name3;
			string ecosProtocol;
			while (true)
			{
				string option;
				string value;
				ParseOption(option, value);
				if (option.size() == 0)
				{
					break;
				}

				if (option.compare("name1") == 0)
				{
					name = value;
				}
				else if (option.compare("name2") == 0)
				{
					name2 = value;
				}
				else if (option.compare("name3") == 0)
				{
					name3 = value;
				}
				else if (option.compare("addr") == 0)
				{
					address = Utils::Integer::StringToInteger(value, AddressNone);
				}
				else if (option.compare("protocol") == 0)
				{
					ecosProtocol = value;
				}
			}

			const Protocol protocol = EcosAccessoryProtocolToProtocol(ecosProtocol);
			// mapping is stored even for unknown protocols, a later protocol event can complete it
			SetAccessoryMapping(accessoryId, protocol, address);
			if (protocol == ProtocolNone)
			{
				// RailControl can not control this accessory, so it is not offered for import
				return;
			}

			AccessoryCacheEntry cacheEntry(accessoryCache.GetControlId());
			// the ECoS object ID is the unique key of the accessory
			cacheEntry.SetMatchKey(accessoryId);
			cacheEntry.SetProtocol(protocol);
			cacheEntry.SetAddress(address);

			if (name2.size())
			{
				name += " " + name2;
			}
			if (name3.size())
			{
				name += " " + name3;
			}
			cacheEntry.SetName(name);
			accessoryCache.Save(cacheEntry);

			logger->Info(Languages::TextFoundAccessoryInEcosDatabase, address, name, name2, name3);
		}

		void EsuCAN::ParseFeedbackData()
		{
			const int moduleId = ParseInt();
			const int moduleIdHuman = moduleId - OffsetFeedbackModuleAddress;
			const int moduleIdMachine = moduleId - OffsetFeedbackModuleAddress - 1;
			if ((moduleId < MinFeedbackModuleId) || (moduleId > MaxFeedbackModuleId))
			{
				logger->Error(Languages::TextFeedbackModuleNotSupported, moduleIdHuman,
					MaxFeedbackModuleId - OffsetFeedbackModuleAddress);
				return;
			}
			SendActivateUpdates(moduleId);

			int ports = 0;
			string name;
			while (true)
			{
				string option;
				string value;
				ParseOption(option, value);
				if (option.size() == 0)
				{
					break;
				}

				if (option.compare("ports") == 0)
				{
					ports = Utils::Integer::StringToInteger(value, 16);
					name = "Module " + Utils::Utils::ToStringWithLeadingZeros(moduleIdHuman, 3) + " Pin ";
				}
			}

			FeedbackCacheEntry cacheEntry(feedbackCache.GetControlId());
			for (int pinOfModule = 1; pinOfModule <= ports; ++pinOfModule)
			{
				int pin = (moduleIdMachine * 16) + pinOfModule;
				const string pinAsText = Utils::Utils::ToStringWithLeadingZeros(pinOfModule, 2);
				cacheEntry.SetMatchKey(to_string(moduleId) + "/" + pinAsText);
				cacheEntry.SetFeedbackID(FeedbackNone);
				cacheEntry.SetPin(pin);
				cacheEntry.SetName(name + pinAsText);
				feedbackCache.Save(cacheEntry);
			}

			logger->Info(Languages::TextFoundFeedbackModuleInEcosDatabase, moduleIdHuman);
		}

		void EsuCAN::ParseOption(string& option, string& value)
		{
			SkipWhiteSpace();
			option = ReadUntilChar('[');
			if (!CheckAndConsumeChar('['))
			{
				return;
			}
			if (GetChar() == '"')
			{
				CheckAndConsumeChar('"');
				value = ReadQuotedString();
			}
			else
			{
				value = ReadUntilChar(']');
			}
			CheckAndConsumeChar(']');
		}

		void EsuCAN::ParseOptionInt(string& option, int& value)
		{
			string stringValue;
			ParseOption(option, stringValue);
			value = Utils::Integer::StringToInteger(stringValue, 0);
		}

		void EsuCAN::ParseOptionHex(string& option, int& value)
		{
			string stringValue;
			ParseOption(option, stringValue);
			value = Utils::Integer::HexToInteger(stringValue, 0);
		}

		void EsuCAN::ParseEvent()
		{
			if (CompareAndConsume("VENT", 4) == false)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			ParseInt();
			if (CheckGraterThenAtLineEnd() == false)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			ParseBlock(&EsuCAN::ParseEventLine);
		}

		void EsuCAN::ParseEventLine()
		{
			int object = ParseInt();
			SkipWhiteSpace();

			if (object >= MinAccessoryId)
			{
				ParseAccessoryEvent(object);
				return;
			}

			if (object >= MinLocoId)
			{
				ParseLocoEvent(object);
				return;
			}

			if ((object >= MinFeedbackModuleId) && (object <= MaxFeedbackModuleId))
			{
				ParseFeedbackEvent(object);
				return;
			}

			if (object == 1)
			{
				ParseBoosterEvent();
				return;
			}

			string event = ReadUntilLineEnd();
			logger->HexIn(event);
		}

		void EsuCAN::ParseBoosterEvent()
		{
			if (Compare("status[GO]", 10))
			{
				manager->Booster(ControlTypeHardware, BoosterStateGo);
			}
			else if (Compare("status[STOP]", 12))
			{
				manager->Booster(ControlTypeHardware, BoosterStateStop);
			}
		}

		void EsuCAN::ParseLocoEvent(int loco)
		{
			while (true)
			{
				string option;
				string value;
				ParseOption(option, value);
				if (option.size() == 0)
				{
					return;
				}
				ParseLocoEventOption(loco, option, value);
			}
		}

		void EsuCAN::ParseLocoEventOption(const int loco, const string& option, const string& value)
		{
			if (option.compare("addr") == 0)
			{
				SetLocoAddress(loco, Utils::Integer::StringToInteger(value, AddressNone));
				return;
			}

			if (option.compare("protocol") == 0)
			{
				SetLocoProtocol(loco, EcosLocoProtocolToProtocol(value));
				return;
			}

			if ((option.compare("msg") == 0) && (value.compare("CONTROL_LOST") == 0))
			{
				LocoControlLost(loco);
				return;
			}

			if (option.compare("funcdesc") == 0)
			{
				ParseLocoFunctionDescription(loco, value);
				return;
			}

			if (option.compare("funcicon") == 0)
			{
				ParseLocoFunctionIcon(loco, value);
				return;
			}

			const ProtocolAddress protocolAddress = GetLocoProtocolAddress(loco);
			const Protocol protocol = protocolAddress.first;
			const Address address = protocolAddress.second;
			if ((protocol == ProtocolNone) || (address == AddressNone))
			{
				return;
			}

			if (option.compare("speed") == 0)
			{
				Speed speed = Utils::Integer::StringToInteger(value) << 3;
				manager->LocoSpeed(ControlTypeHardware, controlID, protocol, address, speed);
				return;
			}

			if (option.compare("dir") == 0)
			{
				Orientation orientation = (Utils::Integer::StringToInteger(value) == 1 ? OrientationLeft : OrientationRight);
				manager->LocoOrientation(ControlTypeHardware, controlID, protocol, address, orientation);
				return;
			}

			if (option.compare("func") == 0)
			{
				deque < string > valueList;
				Utils::Utils::SplitString(value, ",", valueList);
				if (valueList.size() < 2)
				{
					logger->Error(Languages::TextInvalidDataReceived);
					return;
				}
				DataModel::LocoFunctionNr function = Utils::Integer::StringToInteger(valueList[0], 0);
				DataModel::LocoFunctionState on = Utils::Utils::StringToBool(valueList[1])
					? DataModel::LocoFunctionStateOn : DataModel::LocoFunctionStateOff;
				manager->LocoFunctionState(ControlTypeHardware, controlID, protocol, address, function, on);
				return;
			}
		}

		void EsuCAN::RequestLocoControl(const int locoId)
		{
			{
				std::lock_guard<std::mutex> lock(controlledLocosMutex);
				if (controlledLocos.count(locoId) > 0)
				{
					return;
				}
				controlledLocos.insert(locoId);
			}
			SendRequestControl(locoId);
		}

		void EsuCAN::LocoControlLost(const int locoId)
		{
			std::lock_guard<std::mutex> lock(controlledLocosMutex);
			controlledLocos.erase(locoId);
		}

		void EsuCAN::ReleaseAllLocoControls()
		{
			std::set<int> locosToRelease;
			{
				std::lock_guard<std::mutex> lock(controlledLocosMutex);
				locosToRelease.swap(controlledLocos);
			}
			if (!tcp.IsConnected())
			{
				return;
			}
			for (const int locoId : locosToRelease)
			{
				SendReleaseControl(locoId);
			}
		}

		void EsuCAN::ParseAccessoryEvent(int accessory)
		{
			while (true)
			{
				string option;
				string value;
				ParseOption(option, value);
				if (option.size() == 0)
				{
					return;
				}
				ParseAccessoryEventOption(accessory, option, value);
			}
		}

		void EsuCAN::ParseAccessoryEventOption(const int accessory, const string& option, const string& stringValue)
		{
			if (option.compare("protocol") == 0)
			{
				SetAccessoryProtocol(accessory, EcosAccessoryProtocolToProtocol(stringValue));
				return;
			}

			const int value = Utils::Integer::StringToInteger(stringValue, 0);

			if (option.compare("addr") == 0)
			{
				SetAccessoryAddress(accessory, (value > 0 ? value : AddressNone));
				return;
			}

			if (option.compare("state") == 0)
			{
				const ProtocolAddress protocolAddress = GetAccessoryProtocolAddress(accessory);
				const Protocol protocol = protocolAddress.first;
				const Address address = protocolAddress.second;
				if ((protocol == ProtocolNone) || (address == AddressNone))
				{
					return;
				}
				DataModel::AccessoryState state = (
				    value == 0 ? DataModel::AccessoryStateOn : DataModel::AccessoryStateOff);
				manager->AccessoryBaseState(ControlTypeHardware, controlID, protocol, address, state);
				return;
			}
		}

		void EsuCAN::ParseFeedbackEvent(int feedback)
		{
			string option;
			int value;
			ParseOptionHex(option, value);

			if (option.compare("state") == 0)
			{
				unsigned int module1 = (feedback - MinFeedbackModuleId) << 1;
				unsigned int module2 = module1 + 1;
				uint8_t moduleData1 = value & 0xFF;
				uint8_t moduleData2 = (value >> 8) & 0xFF;
				CheckFeedbackDiff(module1, moduleData1);
				CheckFeedbackDiff(module2, moduleData2);
				return;
			}
		}

		void EsuCAN::CheckFeedbackDiff(unsigned int module, uint8_t data)
		{
			if (module >= MaxFeedbackModules)
			{
				logger->Error(Languages::TextFeedbackModuleNotSupported, module, MaxFeedbackModules - 1);
				return;
			}
			uint8_t oldData = feedbackMemory[module];
			if (oldData == data)
			{
				return;
			}

			for (unsigned int pin = 0; pin < 8; ++pin)
			{
				uint8_t oldPinData = (oldData >> pin) & 0x01;
				uint8_t pinData = (data >> pin) & 0x01;
				if (oldPinData == pinData)
				{
					continue;
				}
				const unsigned int address = (module << 3) + pin + 1;
				const DataModel::Feedback::FeedbackState state =
				    pinData == 1 ? DataModel::Feedback::FeedbackStateOccupied : DataModel::Feedback::FeedbackStateFree;
				manager->FeedbackState(controlID, address, state);
				logger->Info(Languages::TextFeedbackChange, address & 0x000F, address >> 4, state);
			}
			feedbackMemory[module] = data;
		}

		void EsuCAN::ParseEndLine()
		{
			if (CompareAndConsume("<END", 4) == false)
			{
				logger->Error(Languages::TextInvalidDataReceived);
				return;
			}
			int i = ParseInt();
			if (i == 0)
			{
				return;
			}
			SkipWhiteSpace();
			string error = ReadUntilChar('>');
			logger->Error(Languages::TextControlReturnedError, error);
		}

		string EsuCAN::ReadUntilChar(const char c)
		{
			string out;
			while (true)
			{
				const char readChar = GetChar();
				if (readChar == c || readChar == 0)
				{
					return out;
				}
				out.append(1, ReadAndConsumeChar());
			}
		}

		string EsuCAN::ReadUntilLineEnd()
		{
			string out = ReadUntilChar('\n');
			return out;
		}

		string EsuCAN::ReadQuotedString()
		{
			// the opening quote is already consumed
			// a doubled quote ("") inside the string stands for a single quote
			string out;
			while (true)
			{
				const char readChar = GetChar();
				if (readChar == 0)
				{
					// end of line without closing quote
					return out;
				}
				ReadAndConsumeChar();
				if (readChar != '"')
				{
					out.append(1, readChar);
					continue;
				}
				if (GetChar() != '"')
				{
					// closing quote
					return out;
				}
				ReadAndConsumeChar();
				out.append(1, '"');
			}
		}

		bool EsuCAN::Compare(const char* reference, const size_t size) const
		{
			for (size_t index = 0; index < size; ++index)
			{
				if (GetChar(index) != reference[index])
				{
					return false;
				}
			}
			return true;
		}

		bool EsuCAN::CompareAndConsume(const char* reference, const size_t size)
		{
			for (size_t index = 0; index < size; ++index)
			{
				if (ReadAndConsumeChar() != reference[index])
				{
					return false;
				}
			}
			return true;
		}

		bool EsuCAN::SkipOptionalChar(const char charToSkip)
		{
			if (charToSkip == GetChar())
			{
				++readBufferPosition;
				return true;
			}
			return false;
		}

		bool EsuCAN::IsNumber() const
		{
			const char c = GetChar();
			return (c >= '0' && c <= '9');
		}

		int EsuCAN::ParseInt()
		{
			SkipWhiteSpace();
			int out = 0;
			while (IsNumber())
			{
				out *= 10;
				out += ReadAndConsumeChar() - '0';
			}
			return out;
		}
	} // namespace
} // namespace
