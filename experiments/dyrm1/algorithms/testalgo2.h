#pragma once

#include "algorithm.h"

// Test algorithm simply bit crushes the source audio in chronological order

class TestAlgo2 : public Algorithm
{
    public:
        TestAlgo2(float* sourceAudio, uint8_t* encodedData, float* decodedAudio)
            : Algorithm(sourceAudio, encodedData, decodedAudio)
        {
        }
        void doInitialEncoding() override
        {
            // Implementation of initial encoding for TestAlgo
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

            _encodedData[_bitsEncoded / 8] = static_cast<uint8_t>((_sourceAudio[_bitsEncoded / 8] + 1.0f) * 127.5f) >> 4; // Bit crush to 4 bits
            _bitsEncoded += _bitsPerChunk;
        }
};