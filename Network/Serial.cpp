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

#include <cerrno>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>

#include "Network/Select.h"
#include "Network/Serial.h"
#include "Utils/Network.h"
#include "Utils/Utils.h"

namespace Network
{
	void Serial::Init()
	{
		consecutiveEmptyReads = 0;
		fileHandle = open(tty.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK);
		if (!IsConnected())
		{
			logger->Error(Languages::TextUnableToOpenSerial, tty);
			return;
		}
		Utils::Network::SetCloseOnExec(fileHandle);

		struct termios options;
		options.c_cflag = 0;
		options.c_cc[VMIN] = 1;     // read one byte at least
		options.c_cc[VTIME] = 0;    // timeout disabled
		options.c_lflag = 0;
		options.c_iflag = 0;
		options.c_oflag = 0;
		cfsetispeed(&options, dataSpeed);
		cfsetospeed(&options, dataSpeed);
		switch (dataBits)
		{
			case 5:
				options.c_cflag |= CS5;     // 5 data bits
				break;

			case 6:
				options.c_cflag |= CS6;     // 6 data bits
				break;

			case 7:
				options.c_cflag |= CS7;     // 7 data bits
				break;

			case 8:
			default:
				options.c_cflag |= CS8;     // 8 data bits
				break;
		}

		if (stopBits == 2)
		{
			options.c_cflag |= CSTOPB; // 2 stop bit
		}
		// else 1 stop bit

		switch (parity)
		{
			case 'E':
			case 'e':
				options.c_cflag |= PARENB; // even parity
				break;

			case 'O':
			case 'o':
				options.c_cflag |= PARENB;
				options.c_cflag |= PARODD; // odd parity
				break;

			// default: no parity
		}

		// CSIZE not set: no datasize
		if (hardwareFlowControl == true)
		{
			options.c_cflag |= CRTSCTS;  // hardware flow control
		}
		options.c_cflag |= CLOCAL;  // ignore control lines
		options.c_cflag |= CREAD;   // enable receiver
		tcsetattr(fileHandle, TCSANOW, &options); // store options
		ClearBuffers();
	}

	void Serial::Close()
	 {
		std::lock_guard<std::mutex> Guard(fileHandleMutex);
		if (fileHandle == -1)
		{
			return;
		}
		close(fileHandle);
		fileHandle = -1;
	 }

	void Serial::CloseAfterError(const int errorFileHandle)
	{
		std::lock_guard<std::mutex> Guard(fileHandleMutex);
		if ((fileHandle == -1) || (fileHandle != errorFileHandle))
		{
			return;
		}
		close(fileHandle);
		fileHandle = -1;
	}

	ssize_t Serial::Send(const unsigned char* data, const size_t size)
	{
		int sendFileHandle;
		{
			std::lock_guard<std::mutex> Guard(fileHandleMutex);
			if (fileHandle == -1)
			{
				errno = ENOTCONN;
				return -1;
			}
			sendFileHandle = fileHandle;
		}

		if (sendFileHandle >= FD_SETSIZE)
		{
			errno = EINVAL;
			return -1;
		}

		size_t written = 0;
		while (written < size)
		{
			// With hardware flow control write() may block forever (e.g. on Cygwin even with O_NONBLOCK)
			// if the other side does not assert CTS. So check CTS before writing.
			if ((hardwareFlowControl) && (!WaitForClearToSend(sendFileHandle)))
			{
				errno = ETIMEDOUT;
				return -1;
			}

			fd_set set;
			FD_ZERO(&set);
			FD_SET(sendFileHandle, &set);
			struct timeval tvTimeout;
			tvTimeout.tv_sec = 0;
			tvTimeout.tv_usec = 100000;

			ssize_t ret = TEMP_FAILURE_RETRY(select(sendFileHandle + 1, NULL, &set, NULL, &tvTimeout));
			if (ret < 0)
			{
				const int savedErrno = errno;
				CloseAfterError(sendFileHandle);
				errno = savedErrno;
				return -1;
			}
			if (ret == 0)
			{
				errno = ETIMEDOUT;
				return -1;
			}

			ret = write(sendFileHandle, data + written, size - written);
			if (ret < 0)
			{
				if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR))
				{
					// temporary problem, keep the line open
					return -1;
				}
				// fatal error (e.g. USB adapter unplugged)
				const int savedErrno = errno;
				CloseAfterError(sendFileHandle);
				errno = savedErrno;
				return -1;
			}
			if (ret == 0)
			{
				CloseAfterError(sendFileHandle);
				errno = EIO;
				return -1;
			}
			written += ret;
		}

		return written;
	}

	bool Serial::WaitForClearToSend(const int sendFileHandle)
	{
		const unsigned int MaxWaitCycles = 10; // 10 * 100ms = 1s
		for (unsigned int waitCycle = 0; waitCycle < MaxWaitCycles; ++waitCycle)
		{
			int status = 0;
			if (ioctl(sendFileHandle, TIOCMGET, &status) == -1)
			{
				// status of modem lines not available, do not block sending
				return true;
			}
			if ((status & TIOCM_CTS) != 0)
			{
				return true;
			}
			Utils::Utils::SleepForMilliseconds(100);
		}
		return false;
	}

	bool Serial::Receive(std::string& data, const size_t maxData, const unsigned int timeoutS, const unsigned int timeoutUS)
	{
		const size_t dataBufferSize = 1024;
		unsigned char dataBuffer[dataBufferSize];
		const size_t max = maxData > dataBufferSize ? dataBufferSize : maxData;
		ssize_t ret = Receive(dataBuffer, max, timeoutS, timeoutUS);
		if (ret <= 0)
		{
			return false;
		}
		data.append(reinterpret_cast<char*>(dataBuffer), ret);
		return true;
	}

	ssize_t Serial::Receive(unsigned char* data, const size_t maxData, const unsigned int timeoutS, const unsigned int timeoutUS)
	{
		int receiveFileHandle;
		{
			std::lock_guard<std::mutex> Guard(fileHandleMutex);
			if (fileHandle == -1)
			{
				return -1;
			}
			receiveFileHandle = fileHandle;
		}

		if (receiveFileHandle >= FD_SETSIZE)
		{
			return -1;
		}
		fd_set set;
		FD_ZERO(&set);
		FD_SET(receiveFileHandle, &set);
		struct timeval tvTimeout;
		tvTimeout.tv_sec = timeoutS;
		tvTimeout.tv_usec = timeoutUS;

		ssize_t ret = TEMP_FAILURE_RETRY(select(receiveFileHandle + 1, &set, NULL, NULL, &tvTimeout));
		if (ret <= 0)
		{
			if (ret == 0)
			{
				errno = ETIMEDOUT;
			}
			else
			{
				const int savedErrno = errno;
				CloseAfterError(receiveFileHandle);
				errno = savedErrno;
			}
			return -1;
		}
		ret = read(receiveFileHandle, data, maxData);
		if (ret < 0)
		{
			if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR))
			{
				// temporary problem, keep the line open
				errno = ETIMEDOUT;
				return -1;
			}
			// fatal error (e.g. USB adapter unplugged)
			const int savedErrno = errno;
			CloseAfterError(receiveFileHandle);
			errno = savedErrno;
			return -1;
		}
		if (ret == 0)
		{
			// select reported data, but there is none: the line has probably been hung up.
			// To be tolerant against single spurious empty reads the line is closed only if this happens repeatedly.
			++consecutiveEmptyReads;
			if (consecutiveEmptyReads >= MaxConsecutiveEmptyReads)
			{
				CloseAfterError(receiveFileHandle);
				errno = ECONNRESET;
				return -1;
			}
			errno = ETIMEDOUT;
			return -1;
		}
		consecutiveEmptyReads = 0;
		return ret;
	}

	bool Serial::ReceiveExact(std::string& data, const size_t length, const unsigned int timeoutS, const unsigned int timeoutUS)
	{
		const size_t startSize = data.length();
		const size_t endSize = startSize + length;
		while (endSize > data.length())
		{
			bool ret = Receive(data, endSize - data.length(), timeoutS, timeoutUS);
			if (!ret)
			{
				return false;
			}
		}
		return true;
	}

	ssize_t Serial::ReceiveExact(unsigned char* data, const size_t length, const unsigned int timeoutS, const unsigned int timeoutUS)
	{
		size_t actualSize = 0;
		while (actualSize < length)
		{
			ssize_t ret = Receive(data + actualSize, length - actualSize, timeoutS, timeoutUS);
			if (ret <= 0)
			{
				// FIXME: Why not return -1 ?
				return actualSize;
			}
			actualSize += ret;
		}
		return actualSize;
	}
}
