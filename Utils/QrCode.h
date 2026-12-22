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

#include <cstdint>
#include <string>
#include <vector>

namespace Utils
{
	// Minimal QR code encoder (ISO/IEC 18004).
	// Encodes a text in byte mode with error correction level M.
	// The smallest possible version (1 to 40) is chosen automatically.
	class QrCode
	{
		public:
			QrCode() = delete;
			QrCode(const QrCode&) = delete;
			QrCode& operator=(const QrCode&) = delete;

			explicit QrCode(const std::string& text);

			inline bool IsValid() const
			{
				return size > 0;
			}

			inline int GetSize() const
			{
				return size;
			}

			inline bool GetModule(const int x, const int y) const
			{
				return modules[y][x];
			}

			// returns an SVG image of the QR code including a quiet zone of border modules
			std::string GetSvg(const int border = 4, const int pixelSize = 200) const;

		private:
			typedef std::vector<uint8_t> Bytes;

			static int GetNumRawDataModules(const int version);
			static int GetNumDataCodewords(const int version);
			static std::vector<int> GetAlignmentPatternPositions(const int version, const int size);
			static uint8_t ReedSolomonMultiply(const uint8_t x, const uint8_t y);
			static Bytes ReedSolomonComputeDivisor(const int degree);
			static Bytes ReedSolomonComputeRemainder(const Bytes& data, const Bytes& divisor);

			Bytes AddEccAndInterleave(const Bytes& data) const;
			void DrawFunctionPatterns();
			void DrawFinderPattern(const int x, const int y);
			void DrawAlignmentPattern(const int x, const int y);
			void DrawFormatBits(const int mask);
			void DrawVersion();
			void DrawCodewords(const Bytes& data);
			void ApplyMask(const int mask);
			long GetPenaltyScore() const;
			void SetFunctionModule(const int x, const int y, const bool isDark);

			int version;
			int size;
			std::vector<std::vector<bool>> modules;
			std::vector<std::vector<bool>> isFunction;
	};
} // namespace Utils

