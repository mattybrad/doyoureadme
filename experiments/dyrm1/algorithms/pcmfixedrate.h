#pragma once

#include "algorithm.h"
#include "../bitfunctions.h"

// PCM, fixed at source sample rate, bit rate sacrificed

class PCMFixedRate : public Algorithm
{
    public:
        PCMFixedRate(float* sourceAudio, uint8_t* encodedData, float* decodedAudio)
            : Algorithm(sourceAudio, encodedData, decodedAudio)
        {
        }
        void doInitialEncoding() override
        {
            _bitPos = 0;
            _byteNum = 0;
            _done = false;
            for(int i = 0; i < 1024; i++) {
                _encodedData[i] = 0;
                _uintSampleData[i] = static_cast<uint8_t>((_sourceAudio[i] + 1.0f) * 127.5f);
            }
        }
        void decodeAudioBlock()
        {
            for(uint i = 0; i < _samplesPerBlock; i++)
                _decodedAudio[i] = static_cast<float>(_encodedData[i]) / 255.0f;
        }
        void encodeAudioChunk()
        {
            if(_done)
                return;

            for(uint i=0; i<8; i++) {
                bitWrite(_encodedData[_byteNum], 7-_bitPos, bitRead(_uintSampleData[_byteNum], 7-_bitPos)); // 7-_bitPos to make sure most significant bit is written first
                _byteNum++;
                if(_byteNum >= _samplesPerBlock) {
                    _byteNum = 0;
                    _bitPos++;
                    if(_bitPos >= 8)
                        _done = true;
                }
            }
        }

    private:
        uint _bitPos;
        uint _byteNum;
        bool _done = false;
        uint8_t _uintSampleData[1024];
};