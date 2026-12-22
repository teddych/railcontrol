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
#include <climits>
#include <cstdlib>
#include <sstream>

#include "Utils/QrCode.h"

using std::string;
using std::vector;

namespace Utils
{
	namespace
	{
		const int QrMinVersion = 1;
		const int QrMaxVersion = 40;

		// error correction level M
		const int QrFormatBitsEccLevelM = 0;

		const int QrEccCodewordsPerBlockM[QrMaxVersion + 1] =
		{
			-1, 10, 16, 26, 18, 24, 16, 18, 22, 22, 26, 30, 22, 22, 24, 24, 28, 28, 26, 26, 26,
			26, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28
		};

		const int QrNumErrorCorrectionBlocksM[QrMaxVersion + 1] =
		{
			-1, 1, 1, 1, 2, 2, 4, 4, 4, 5, 5, 5, 8, 9, 9, 10, 10, 11, 13, 14, 16,
			17, 17, 18, 20, 21, 23, 25, 26, 28, 29, 31, 33, 35, 37, 38, 40, 43, 45, 47, 49
		};

		inline bool QrGetBit(const long x, const int i)
		{
			return ((x >> i) & 1) != 0;
		}

		void QrAppendBits(vector<bool>& bits, const unsigned int value, const int length)
		{
			for (int i = length - 1; i >= 0; --i)
			{
				bits.push_back(((value >> i) & 1) != 0);
			}
		}
	}

	QrCode::QrCode(const string& text)
	:	version(0),
		size(0)
	{
		const size_t textLength = text.size();

		// find the smallest version that is able to hold the data
		int selectedVersion = 0;
		for (int v = QrMinVersion; v <= QrMaxVersion; ++v)
		{
			const int countBits = (v <= 9 ? 8 : 16);
			const size_t capacityBits = static_cast<size_t>(GetNumDataCodewords(v)) * 8;
			const size_t neededBits = 4 + countBits + (textLength * 8);
			if ((neededBits <= capacityBits) && (textLength < (static_cast<size_t>(1) << countBits)))
			{
				selectedVersion = v;
				break;
			}
		}
		if (selectedVersion == 0)
		{
			return;
		}

		version = selectedVersion;
		size = (version * 4) + 17;

		// encode data in byte mode
		vector<bool> bits;
		QrAppendBits(bits, 0x4, 4);
		QrAppendBits(bits, static_cast<unsigned int>(textLength), (version <= 9 ? 8 : 16));
		for (size_t i = 0; i < textLength; ++i)
		{
			QrAppendBits(bits, static_cast<unsigned char>(text[i]), 8);
		}

		// terminator and padding
		const size_t capacityBits = static_cast<size_t>(GetNumDataCodewords(version)) * 8;
		size_t terminatorBits = capacityBits - bits.size();
		if (terminatorBits > 4)
		{
			terminatorBits = 4;
		}
		QrAppendBits(bits, 0, static_cast<int>(terminatorBits));
		QrAppendBits(bits, 0, static_cast<int>((8 - (bits.size() % 8)) % 8));
		for (unsigned int padByte = 0xEC; bits.size() < capacityBits; padByte ^= (0xEC ^ 0x11))
		{
			QrAppendBits(bits, padByte, 8);
		}

		Bytes dataCodewords(bits.size() / 8, 0);
		for (size_t i = 0; i < bits.size(); ++i)
		{
			if (bits[i])
			{
				dataCodewords[i >> 3] |= static_cast<uint8_t>(1 << (7 - (i & 7)));
			}
		}

		modules = vector<vector<bool>>(size, vector<bool>(size, false));
		isFunction = vector<vector<bool>>(size, vector<bool>(size, false));

		DrawFunctionPatterns();
		const Bytes allCodewords = AddEccAndInterleave(dataCodewords);
		DrawCodewords(allCodewords);

		// select the mask with the lowest penalty
		int bestMask = 0;
		long minPenalty = LONG_MAX;
		for (int mask = 0; mask < 8; ++mask)
		{
			ApplyMask(mask);
			DrawFormatBits(mask);
			const long penalty = GetPenaltyScore();
			if (penalty < minPenalty)
			{
				bestMask = mask;
				minPenalty = penalty;
			}
			ApplyMask(mask); // XOR again to undo
		}
		ApplyMask(bestMask);
		DrawFormatBits(bestMask);
		isFunction.clear();
	}

	string QrCode::GetSvg(const int border, const int pixelSize) const
	{
		if (!IsValid())
		{
			return "";
		}
		const int dimension = size + (border * 2);
		std::stringstream svg;
		svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\""
			<< " viewBox=\"0 0 " << dimension << " " << dimension << "\""
			<< " width=\"" << pixelSize << "\" height=\"" << pixelSize << "\""
			<< " shape-rendering=\"crispEdges\">"
			<< "<rect width=\"100%\" height=\"100%\" fill=\"#FFFFFF\"/>"
			<< "<path fill=\"#000000\" d=\"";
		for (int y = 0; y < size; ++y)
		{
			for (int x = 0; x < size; ++x)
			{
				if (modules[y][x])
				{
					svg << "M" << (x + border) << "," << (y + border) << "h1v1h-1z";
				}
			}
		}
		svg << "\"/></svg>";
		return svg.str();
	}

	int QrCode::GetNumRawDataModules(const int version)
	{
		int result = ((16 * version) + 128) * version + 64;
		if (version >= 2)
		{
			const int numAlign = (version / 7) + 2;
			result -= ((25 * numAlign) - 10) * numAlign - 55;
			if (version >= 7)
			{
				result -= 36;
			}
		}
		return result;
	}

	int QrCode::GetNumDataCodewords(const int version)
	{
		return (GetNumRawDataModules(version) / 8)
			- (QrEccCodewordsPerBlockM[version] * QrNumErrorCorrectionBlocksM[version]);
	}

	vector<int> QrCode::GetAlignmentPatternPositions(const int version, const int size)
	{
		vector<int> result;
		if (version == 1)
		{
			return result;
		}
		const int numAlign = (version / 7) + 2;
		const int step = (version == 32) ? 26 : ((((version * 4) + (numAlign * 2) + 1) / ((numAlign * 2) - 2)) * 2);
		result.resize(numAlign);
		result[0] = 6;
		int position = size - 7;
		for (int i = numAlign - 1; i >= 1; --i)
		{
			result[i] = position;
			position -= step;
		}
		return result;
	}

	uint8_t QrCode::ReedSolomonMultiply(const uint8_t x, const uint8_t y)
	{
		int z = 0;
		for (int i = 7; i >= 0; --i)
		{
			z = (z << 1) ^ ((z >> 7) * 0x11D);
			z ^= ((y >> i) & 1) * x;
		}
		return static_cast<uint8_t>(z);
	}

	QrCode::Bytes QrCode::ReedSolomonComputeDivisor(const int degree)
	{
		Bytes result(degree, 0);
		result[degree - 1] = 1;
		uint8_t root = 1;
		for (int i = 0; i < degree; ++i)
		{
			for (size_t j = 0; j < result.size(); ++j)
			{
				result[j] = ReedSolomonMultiply(result[j], root);
				if ((j + 1) < result.size())
				{
					result[j] ^= result[j + 1];
				}
			}
			root = ReedSolomonMultiply(root, 0x02);
		}
		return result;
	}

	QrCode::Bytes QrCode::ReedSolomonComputeRemainder(const Bytes& data, const Bytes& divisor)
	{
		Bytes result(divisor.size(), 0);
		for (uint8_t b : data)
		{
			const uint8_t factor = static_cast<uint8_t>(b ^ result[0]);
			result.erase(result.begin());
			result.push_back(0);
			for (size_t i = 0; i < result.size(); ++i)
			{
				result[i] ^= ReedSolomonMultiply(divisor[i], factor);
			}
		}
		return result;
	}

	QrCode::Bytes QrCode::AddEccAndInterleave(const Bytes& data) const
	{
		const int numBlocks = QrNumErrorCorrectionBlocksM[version];
		const int blockEccLength = QrEccCodewordsPerBlockM[version];
		const int rawCodewords = GetNumRawDataModules(version) / 8;
		const int numShortBlocks = numBlocks - (rawCodewords % numBlocks);
		const int shortBlockLength = rawCodewords / numBlocks;

		vector<Bytes> blocks;
		const Bytes divisor = ReedSolomonComputeDivisor(blockEccLength);
		size_t k = 0;
		for (int i = 0; i < numBlocks; ++i)
		{
			const size_t dataLength = static_cast<size_t>(shortBlockLength - blockEccLength + (i < numShortBlocks ? 0 : 1));
			Bytes block(data.begin() + k, data.begin() + k + dataLength);
			k += dataLength;
			const Bytes ecc = ReedSolomonComputeRemainder(block, divisor);
			if (i < numShortBlocks)
			{
				block.push_back(0);
			}
			block.insert(block.end(), ecc.begin(), ecc.end());
			blocks.push_back(block);
		}

		Bytes result;
		for (size_t i = 0; i < blocks[0].size(); ++i)
		{
			for (size_t j = 0; j < blocks.size(); ++j)
			{
				if ((i != static_cast<size_t>(shortBlockLength - blockEccLength)) || (j >= static_cast<size_t>(numShortBlocks)))
				{
					result.push_back(blocks[j][i]);
				}
			}
		}
		return result;
	}

	void QrCode::SetFunctionModule(const int x, const int y, const bool isDark)
	{
		modules[y][x] = isDark;
		isFunction[y][x] = true;
	}

	void QrCode::DrawFunctionPatterns()
	{
		// timing patterns
		for (int i = 0; i < size; ++i)
		{
			SetFunctionModule(6, i, (i % 2) == 0);
			SetFunctionModule(i, 6, (i % 2) == 0);
		}

		// finder patterns including separators
		DrawFinderPattern(3, 3);
		DrawFinderPattern(size - 4, 3);
		DrawFinderPattern(3, size - 4);

		// alignment patterns
		const vector<int> alignPositions = GetAlignmentPatternPositions(version, size);
		const size_t numAlign = alignPositions.size();
		for (size_t i = 0; i < numAlign; ++i)
		{
			for (size_t j = 0; j < numAlign; ++j)
			{
				if (((i == 0) && (j == 0)) || ((i == 0) && (j == numAlign - 1)) || ((i == numAlign - 1) && (j == 0)))
				{
					continue;
				}
				DrawAlignmentPattern(alignPositions[i], alignPositions[j]);
			}
		}

		// reserve format and version areas
		DrawFormatBits(0);
		DrawVersion();
	}

	void QrCode::DrawFinderPattern(const int x, const int y)
	{
		for (int dy = -4; dy <= 4; ++dy)
		{
			for (int dx = -4; dx <= 4; ++dx)
			{
				const int distance = std::max(std::abs(dx), std::abs(dy));
				const int xx = x + dx;
				const int yy = y + dy;
				if ((xx >= 0) && (xx < size) && (yy >= 0) && (yy < size))
				{
					SetFunctionModule(xx, yy, (distance != 2) && (distance != 4));
				}
			}
		}
	}

	void QrCode::DrawAlignmentPattern(const int x, const int y)
	{
		for (int dy = -2; dy <= 2; ++dy)
		{
			for (int dx = -2; dx <= 2; ++dx)
			{
				SetFunctionModule(x + dx, y + dy, std::max(std::abs(dx), std::abs(dy)) != 1);
			}
		}
	}

	void QrCode::DrawFormatBits(const int mask)
	{
		const int data = (QrFormatBitsEccLevelM << 3) | mask;
		int remainder = data;
		for (int i = 0; i < 10; ++i)
		{
			remainder = (remainder << 1) ^ ((remainder >> 9) * 0x537);
		}
		const int bits = ((data << 10) | remainder) ^ 0x5412;

		// first copy
		for (int i = 0; i <= 5; ++i)
		{
			SetFunctionModule(8, i, QrGetBit(bits, i));
		}
		SetFunctionModule(8, 7, QrGetBit(bits, 6));
		SetFunctionModule(8, 8, QrGetBit(bits, 7));
		SetFunctionModule(7, 8, QrGetBit(bits, 8));
		for (int i = 9; i < 15; ++i)
		{
			SetFunctionModule(14 - i, 8, QrGetBit(bits, i));
		}

		// second copy
		for (int i = 0; i < 8; ++i)
		{
			SetFunctionModule(size - 1 - i, 8, QrGetBit(bits, i));
		}
		for (int i = 8; i < 15; ++i)
		{
			SetFunctionModule(8, size - 15 + i, QrGetBit(bits, i));
		}
		SetFunctionModule(8, size - 8, true); // dark module
	}

	void QrCode::DrawVersion()
	{
		if (version < 7)
		{
			return;
		}
		int remainder = version;
		for (int i = 0; i < 12; ++i)
		{
			remainder = (remainder << 1) ^ ((remainder >> 11) * 0x1F25);
		}
		const long bits = (static_cast<long>(version) << 12) | remainder;
		for (int i = 0; i < 18; ++i)
		{
			const bool bit = QrGetBit(bits, i);
			const int a = size - 11 + (i % 3);
			const int b = i / 3;
			SetFunctionModule(a, b, bit);
			SetFunctionModule(b, a, bit);
		}
	}

	void QrCode::DrawCodewords(const Bytes& data)
	{
		const size_t totalBits = data.size() * 8;
		size_t i = 0;
		for (int right = size - 1; right >= 1; right -= 2)
		{
			if (right == 6)
			{
				right = 5;
			}
			for (int vertical = 0; vertical < size; ++vertical)
			{
				for (int j = 0; j < 2; ++j)
				{
					const int x = right - j;
					const bool upward = ((right + 1) & 2) == 0;
					const int y = upward ? (size - 1 - vertical) : vertical;
					if ((!isFunction[y][x]) && (i < totalBits))
					{
						modules[y][x] = QrGetBit(data[i >> 3], 7 - static_cast<int>(i & 7));
						++i;
					}
				}
			}
		}
	}

	void QrCode::ApplyMask(const int mask)
	{
		for (int y = 0; y < size; ++y)
		{
			for (int x = 0; x < size; ++x)
			{
				bool invert;
				switch (mask)
				{
					case 0:
						invert = ((x + y) % 2) == 0;
						break;

					case 1:
						invert = (y % 2) == 0;
						break;

					case 2:
						invert = (x % 3) == 0;
						break;

					case 3:
						invert = ((x + y) % 3) == 0;
						break;

					case 4:
						invert = (((x / 3) + (y / 2)) % 2) == 0;
						break;

					case 5:
						invert = (((x * y) % 2) + ((x * y) % 3)) == 0;
						break;

					case 6:
						invert = ((((x * y) % 2) + ((x * y) % 3)) % 2) == 0;
						break;

					case 7:
					default:
						invert = ((((x + y) % 2) + ((x * y) % 3)) % 2) == 0;
						break;
				}
				if ((invert) && (!isFunction[y][x]))
				{
					modules[y][x] = !modules[y][x];
				}
			}
		}
	}

	long QrCode::GetPenaltyScore() const
	{
		long result = 0;

		// N1: runs of five or more modules of the same color in rows and columns
		for (int a = 0; a < size; ++a)
		{
			int runRow = 1;
			int runColumn = 1;
			for (int b = 1; b <= size; ++b)
			{
				if ((b < size) && (modules[a][b] == modules[a][b - 1]))
				{
					++runRow;
				}
				else
				{
					if (runRow >= 5)
					{
						result += 3 + (runRow - 5);
					}
					runRow = 1;
				}

				if ((b < size) && (modules[b][a] == modules[b - 1][a]))
				{
					++runColumn;
				}
				else
				{
					if (runColumn >= 5)
					{
						result += 3 + (runColumn - 5);
					}
					runColumn = 1;
				}
			}
		}

		// N2: 2x2 blocks of the same color
		for (int y = 0; y < size - 1; ++y)
		{
			for (int x = 0; x < size - 1; ++x)
			{
				const bool color = modules[y][x];
				if ((color == modules[y][x + 1]) && (color == modules[y + 1][x]) && (color == modules[y + 1][x + 1]))
				{
					result += 3;
				}
			}
		}

		// N3: finder like patterns in rows and columns
		static const bool Pattern1[11] = { true, false, true, true, true, false, true, false, false, false, false };
		static const bool Pattern2[11] = { false, false, false, false, true, false, true, true, true, false, true };
		for (int a = 0; a < size; ++a)
		{
			for (int b = 0; b + 11 <= size; ++b)
			{
				bool row1 = true;
				bool row2 = true;
				bool column1 = true;
				bool column2 = true;
				for (int k = 0; k < 11; ++k)
				{
					const bool rowModule = modules[a][b + k];
					const bool columnModule = modules[b + k][a];
					row1 = row1 && (rowModule == Pattern1[k]);
					row2 = row2 && (rowModule == Pattern2[k]);
					column1 = column1 && (columnModule == Pattern1[k]);
					column2 = column2 && (columnModule == Pattern2[k]);
				}
				result += (row1 ? 40 : 0) + (row2 ? 40 : 0) + (column1 ? 40 : 0) + (column2 ? 40 : 0);
			}
		}

		// N4: balance of dark and light modules
		long dark = 0;
		for (int y = 0; y < size; ++y)
		{
			for (int x = 0; x < size; ++x)
			{
				if (modules[y][x])
				{
					++dark;
				}
			}
		}
		const long total = static_cast<long>(size) * size;
		const long k = ((std::labs((dark * 20) - (total * 10)) + total - 1) / total) - 1;
		result += k * 10;
		return result;
	}
} // namespace Utils

