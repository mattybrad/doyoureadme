#include "daisy_seed.h"
#include "daisysp.h"
#include "algorithms/testalgo.h"
#include "algorithms/testalgo2.h"
#include "algorithms/testfreqsplit.h"
#include "algorithms/progressivepcm.h"
#include "algorithms/pcmfixedrate.h"
#include "algorithms/multiband.h"

using namespace daisy;
using namespace daisysp;
using namespace daisy::seed;

// config
const size_t maxSamplesPerBlock = 1024; // maximum number of samples per block
uint samplesPerBlock = 256; // number of samples handled per callback

// globals
float storedAudio[maxSamplesPerBlock];
float decodedAudio[maxSamplesPerBlock];
uint8_t encodedData[maxSamplesPerBlock];

DaisySeed hw;
TestAlgo testAlgo(storedAudio, encodedData, decodedAudio);
TestAlgo2 testAlgo2(storedAudio, encodedData, decodedAudio);
TestFreqSplit testFreqSplit(storedAudio, encodedData, decodedAudio);
ProgressivePCM progressivePCM(storedAudio, encodedData, decodedAudio);
PCMFixedRate pcmFixedRate(storedAudio, encodedData, decodedAudio);
Multiband multiband(storedAudio, encodedData, decodedAudio);


Algorithm* algorithms[] = { &testAlgo, &testAlgo2, &testFreqSplit, &progressivePCM, &pcmFixedRate, &multiband };
uint currentAlgorithmIndex = 3;
uint numAlgorithms = sizeof(algorithms) / sizeof(algorithms[0]);
Algorithm* currentAlgorithm = algorithms[currentAlgorithmIndex];

// function declarations
void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size);

int main(void)
{
	hw.Init();
	hw.StartLog();
	const int numAnalog = 9;
	AdcChannelConfig analogConfig[numAnalog];
	for(int i = 0; i < numAnalog; i++)
	{
		analogConfig[i].InitSingle(hw.GetPin(15 + i));
	}
	hw.adc.Init(analogConfig, numAnalog);
	hw.adc.Start();
	hw.SetAudioBlockSize(samplesPerBlock);
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	hw.StartAudio(AudioCallback);
	while(1) {}
}

// temp stuff
uint numUpdates = 0;
uint32_t lastTick = 0;
uint32_t lastFewTicks[10];
uint lastFewTickIndex = 0;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	uint32_t this_tick = System::GetTick();
	lastFewTicks[lastFewTickIndex] = this_tick - lastTick;
	lastTick = this_tick;
	lastFewTickIndex = (lastFewTickIndex + 1) % 10;
	hw.PrintLine("x: %u", lastFewTicks[(lastFewTickIndex + 9) % 10]); // print so that variables are not optimised away
	/*numUpdates++;
	if(numUpdates % 1000 == 0)
	{
		// Switch to the next algorithm every 100 updates
		currentAlgorithmIndex = (currentAlgorithmIndex + 1) % numAlgorithms;
		currentAlgorithm = algorithms[currentAlgorithmIndex];
	}*/

	// start by decoding any audio received since last callback and supplying it to the output buffer (DAC)
	currentAlgorithm->decodeAudioBlock();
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

	currentAlgorithm->doInitialEncoding();

	// now simulate data transmission by running the stored audio through the encoding algorithm one chunk at a time until receiving a "done" signal
	int potValue = hw.adc.Get(8);
	uint testDataFreq = 500+potValue; // Hz, or bytes/second
	uint bytesPerWindow = (testDataFreq * samplesPerBlock) / hw.AudioSampleRate();

	// to start with, assume 1 byte per chunk
	for(uint i=0; i<bytesPerWindow; i++)
	{
		currentAlgorithm->encodeAudioChunk();
	}
	
}
