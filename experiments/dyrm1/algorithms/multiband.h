#pragma once

#include "algorithm.h"
#include "../bitfunctions.h"
#include "daisysp.h"

using namespace daisysp;
using namespace daisy;

// Test algorithm, PCM with fixed bit depth, divided into bands

class Multiband : public Algorithm
{
    public:
        Multiband(float* sourceAudio, uint8_t* encodedData, float* decodedAudio)
            : Algorithm(sourceAudio, encodedData, decodedAudio)
        {
            _numBands = 4;
            // float bandFreqs[4][8] = {
            //     {1000.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 },
            //     {250.0, 1000.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 },
            //     {125.0, 250.0, 1000.0, 1.0, 1.0, 1.0, 1.0, 1.0 },
            //     {62.5, 125.0, 250.0, 1000.0, 2000.0, 3000.0, 4000.0, 5000.0 },
            // };
            for(uint i = 0; i < _numBands; i++)
            {
                _filters[i].Init(48000.0);
                _filters[i].SetRes(0.2);
                _filters[i].SetDrive(3.0);
                _filters[i].SetFreq(200.0 * i*i + 50.0);
            }
        }
        void doInitialEncoding() override
        {
            _bitsEncoded = 0;
            _stepSize = _samplesPerBlock / 2;
            _byteNum = 0;
            _done = false;
            for(int i = 0; i < 1024; i++) {
                _encodedData[i] = 0;
                _bytesEncoded[i] = false;
            }
        }
        void decodeAudioBlock()
        {
            float lastValid = 0.0f;
            uint tempBand = 2;
            for(uint i = 0; i < _samplesPerBlock; i++)
            {
                if(_bytesEncoded[i]) {
                    uint16_t tally = 0;
                    for(uint j = 0; j < _numBands; j++) {
                        uint8_t bandValue = 0;
                        for(uint k = 0; k < 8; k++) {
                            uint whichByte = i + (k % _numBands);
                            uint whichBit = k / _numBands + (j * (8 / _numBands));
                            bool bitValue = bitRead(_encodedData[whichByte], whichBit);
                            bitWrite(bandValue, 7 - k, bitValue);
                        }
                        if(true || j==tempBand) {
                            tally += bandValue;
                        }
                    }
                    lastValid = static_cast<float>(tally) / (255.0f * _numBands);
                }
                _decodedAudio[i] = lastValid;
            }
        }
        void encodeAudioChunk()
        {
            if(_done) {
                return;
            }

            uint8_t bandValues[_numBands];

            // Get filtered audio for each band (8-bit)
            for(uint i = 0; i < _numBands; i++)
            {
                _filters[i].Process(_sourceAudio[_byteNum]);
                bandValues[i] = static_cast<uint8_t>((_filters[i].Band() + 1.0f) * 127.5f);
            }

            for(uint i = 0; i < _numBands; i++) {
                for(uint j = 0; j < 8; j++) {
                    uint whichByte = _byteNum + (j % _numBands);
                    uint whichBit = j / _numBands + (i * (8 / _numBands));
                    bool bitValue = (bandValues[i] >> (7 - j)) & 1;
                    bitWrite(_encodedData[whichByte], whichBit, bitValue);
                }
            }
            _bytesEncoded[_byteNum] = true;
            _byteNum += _stepSize;
            if(_byteNum >= _samplesPerBlock)
            {
                _done = (_stepSize == _numBands);
                _stepSize /= 2;
                _byteNum = 0;
            }
        }

    private:
        uint _numBands;
        Svf _filters[8];

        uint _stepSize;
        uint _byteNum;
        bool _done = false;
        bool _bytesEncoded[1024];
};