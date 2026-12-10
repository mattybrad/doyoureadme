#pragma once

#include "algorithm.h"
#include "daisysp.h"

using namespace daisysp;
using namespace daisy;

class TestFreqSplit : public Algorithm
{
    public:
        TestFreqSplit(float* sourceAudio, uint8_t* encodedData, float* decodedAudio)
            : Algorithm(sourceAudio, encodedData, decodedAudio)
        {
            for(int i = 0; i < 4; i++)
            {
                _filters[i].Init(48000.0);
                _filters[i].SetRes(0.85);
                _filters[i].SetDrive(0.8);
            }
            _filters[0].SetFreq(100.0);
            _filters[1].SetFreq(250.0);
            _filters[2].SetFreq(625.0);
            _filters[3].SetFreq(1600.0);
        }
        void doInitialEncoding() override
        {
            // Implementation of initial encoding for TestFreqSplit
            _bitsEncoded = 0; // Reset the bit counter at the start of initial encoding
        }
        void decodeAudioBlock()
        {
            for(uint i = 0; i < _samplesPerBlock; i++)
            {
                _decodedAudio[i] = static_cast<float>(_encodedData[i] << 4) / 255.0f;
            }
        }
        void encodeAudioChunk()
        {
            if(_bitsEncoded / 8 >= _samplesPerBlock)
                return;

            uint8_t tally = 0;
            for(int j = 0; j < 4; j++)
            {
                _filters[j].Process(_sourceAudio[_bitsEncoded / 8]);
                tally += static_cast<uint8_t>((_filters[j].Band() + 1.0f) * 127.5f) >> 6;
            }
            _encodedData[_bitsEncoded / 8] = tally;
            _bitsEncoded += _bitsPerChunk;
        }

    private:
        Svf _filters[4];
};