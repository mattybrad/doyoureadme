#pragma once

#include "algorithm.h"

// Test algorithm simply bit crushes the source audio in chronological order

class ProgressivePCM : public Algorithm
{
    public:
        ProgressivePCM(float* sourceAudio, uint8_t* encodedData, float* decodedAudio)
            : Algorithm(sourceAudio, encodedData, decodedAudio)
        {
        }
        void doInitialEncoding() override
        {
            _bitsEncoded = 0;
            _stepSize = _samplesPerBlock / 2;
            _byteNum = 0;
            _done = false;
            for(int i = 0; i < 1024; i++)
                _samplesEncoded[i] = false;
        }
        void decodeAudioBlock()
        {
            float lastValid = 0.0f;
            for(uint i = 0; i < _samplesPerBlock; i++)
            {
                if(_samplesEncoded[i])
                    lastValid = static_cast<float>(_encodedData[i]) / 255.0f;
                _decodedAudio[i] = lastValid;
            }
        }
        void encodeAudioChunk()
        {
            if(_done)
                return;

            _encodedData[_byteNum] = static_cast<uint8_t>((_sourceAudio[_byteNum] + 1.0f) * 127.5f);
            _samplesEncoded[_byteNum] = true;
            _byteNum += _stepSize;
            if(_byteNum >= _samplesPerBlock)
            {
                _done = (_stepSize == 1);
                _stepSize /= 2;
                _byteNum = 0;
            }
        }

    private:
        uint _stepSize;
        uint _byteNum;
        bool _done = false;
        bool _samplesEncoded[1024];
};