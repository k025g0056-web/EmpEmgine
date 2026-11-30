#pragma once
#include<xaudio2.h>
#include<wrl.h>
#include<windows.h>
#include"DataModel/SoundData.h"
#include<vector>
#include<string>

class ManagementAudio{
	Microsoft::WRL::ComPtr<IXAudio2>xAudio2;
	IXAudio2MasteringVoice* mastervoice = nullptr;
	std::vector<SoundData> soundDatas_;

public:
	void Initialize();
	int SoundLoadFile(const std::string& filename );

	void SoundUnload(int soundData);

	void PlaySoundMine(const int& soundData);

	void Release();
};

