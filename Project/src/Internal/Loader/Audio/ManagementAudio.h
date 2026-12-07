#pragma once
#include<xaudio2.h>
#include<wrl.h>
#include<windows.h>
#include"DataModel/SoundData.h"
#include<vector>
#include<string>

struct VoicesMast {
	IXAudio2MasteringVoice* mastervoice = nullptr;

	void deleter() {
		mastervoice->DestroyVoice();
	}
};

struct VoicesMastSorce {
	IXAudio2SourceVoice* pSourceVoice = nullptr;

	void deleter() {
		pSourceVoice->DestroyVoice();
	}
};

class ManagementAudio{
	Microsoft::WRL::ComPtr<IXAudio2>xAudio2;
	VoicesMast voices_;
	std::vector<SoundData> soundDatas_;

public:
	void Initialize();
	int SoundLoadFile(const std::string& filename );

	void SoundUnload(int soundData);

	void PlaySoundMine(const int& soundData);

	void Release();
};

