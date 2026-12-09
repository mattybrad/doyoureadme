#include "daisy_seed.h"
#include "daisysp.h"
#include "algorithms/testalgo.h"

using namespace daisy;
using namespace daisysp;

// config
const size_t maxSamplesPerBlock = 1024; // maximum number of samples per block
uint samplesPerBlock = 256; // number of samples handled per callback

// globals
float storedAudio[maxSamplesPerBlock];
float decodedAudio[maxSamplesPerBlock];
uint8_t encodedData[maxSamplesPerBlock];

DaisySeed hw;
TestAlgo testAlgo(storedAudio, encodedData, decodedAudio);
//Algorithm algorithms[] = { testAlgo };

// function declarations
void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size);

int main(void)
{
	hw.Init();
	hw.SetAudioBlockSize(samplesPerBlock);
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	hw.StartAudio(AudioCallback);
	while(1) {}
}

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	// start by decoding any audio received since last callback and supplying it to the output buffer (DAC)
	testAlgo.decodeAudioBlock();
	for (size_t i = 0; i < size; i++)
	{
		out[0][i] = decodedAudio[i];
		out[1][i] = decodedAudio[i];
	}
	
	// store audio from input buffer into the current window for encoding
	for (size_t i = 0; i < size; i++)
	{
		storedAudio[i] = in[0][i];
	}

	testAlgo.doInitialEncoding();

	// now simulate data transmission by running the stored audio through the encoding algorithm one chunk at a time until receiving a "done" signal
	//uint testDataFreq = 8000; // Hz, or bytes/second
	//uint bytesPerWindow = (testDataFreq * samplesPerBlock) / hw.AudioSampleRate();

	// to start with, assume 1 byte per chunk
	for(uint i=0; i<samplesPerBlock; i++)
	{
		testAlgo.encodeAudioChunk();
	}
	
}
