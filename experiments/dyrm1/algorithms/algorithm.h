#pragma once

class Algorithm
{
    public:
        Algorithm(float* sourceAudio, uint8_t* encodedData, float* decodedAudio) {
            _sourceAudio = sourceAudio;
            _encodedData = encodedData;
            _decodedAudio = decodedAudio;
        }
        virtual void doInitialEncoding() = 0;
        virtual void decodeAudioBlock() = 0;
        virtual void encodeAudioChunk() = 0;
    protected:
        float* _sourceAudio;
        uint8_t* _encodedData;
        float* _decodedAudio;
        uint _samplesPerBlock = 256;
        uint _bitsPerChunk = 8;
        uint _bitsEncoded = 0;
};