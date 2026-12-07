#include "ManagementAudio.h"
#include"Log/ManagementLog.h"

#include<fstream>
#include<cassert>
#include<mfapi.h>
#include <mfidl.h>
#include <mfobjects.h>
#include <mfreadwrite.h>

#pragma comment(lib,"xaudio2.lib")
#pragma comment(lib,"mfplat.lib")
#pragma comment(lib,"Mfreadwrite.lib")
#pragma comment(lib,"mfuuid.lib")

void ManagementAudio::Initialize() {
	HRESULT hr = XAudio2Create(&xAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR);
	assert(SUCCEEDED(hr));

	hr = xAudio2->CreateMasteringVoice(&voices_.mastervoice);
	assert(SUCCEEDED(hr));

	hr = MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET);
	assert(SUCCEEDED(hr));
}

int ManagementAudio::SoundLoadFile(const std::string& filename) {
	
	//ファイル入力ストリームのインスタンス
	std::ifstream file;
	std::string fullpath = std::string("resources/sound/") + filename;
	std::wstring filePathW = ManagementLog::ConvertString(fullpath);
	HRESULT hr;
	Microsoft::WRL::ComPtr<IMFSourceReader> pReader;
	hr = MFCreateSourceReaderFromURL(filePathW.c_str(), nullptr, &pReader);

	Microsoft::WRL::ComPtr<IMFMediaType> pPCMType;
	MFCreateMediaType(&pPCMType);
	pPCMType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
	pPCMType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
	hr = pReader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pPCMType.Get());
	assert(SUCCEEDED(hr));
	Microsoft::WRL::ComPtr<IMFMediaType> pOutType;
	pReader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pOutType);

	WAVEFORMATEX* waveFormat = nullptr;
	MFCreateWaveFormatExFromMFMediaType(pOutType.Get(), &waveFormat, nullptr);

	SoundData soundData = {};
	soundData.wfex = *waveFormat;

	CoTaskMemFree(waveFormat);

	while (true){
		Microsoft::WRL::ComPtr<IMFSample>pSample;
		DWORD streamIndex = 0;
		DWORD flags = 0;
		LONGLONG llTimeStamp = 0;
		hr = pReader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, &streamIndex, &flags, &llTimeStamp, &pSample);
		if (flags&MF_SOURCE_READERF_ENDOFSTREAM) {
			break;
		}

		if (pSample) {
			Microsoft::WRL::ComPtr<IMFMediaBuffer>pBuffer;
			pSample->ConvertToContiguousBuffer(&pBuffer);

			BYTE* pData = nullptr;
			DWORD maxLength = 0;
			DWORD currentLength = 0;

			pBuffer->Lock(&pData, &maxLength, &currentLength);
			soundData.buffer.insert(soundData.buffer.end(), pData, pData + currentLength);
			pBuffer->Unlock();

		}
	}

	soundDatas_.push_back(soundData);
	return static_cast<int>(soundDatas_.size() - 1);
}

void ManagementAudio::SoundUnload(int soundData) {
	soundDatas_[soundData].buffer.clear();
	soundDatas_[soundData].wfex = {};
}

void ManagementAudio::PlaySoundMine(const int& soundData) {
	HRESULT result;

	//波形フォーマットを元にSourceVoiceを生成する
	VoicesMastSorce sorce;
	result = xAudio2.Get()->CreateSourceVoice(&sorce.pSourceVoice, &soundDatas_[soundData].wfex);
	assert(SUCCEEDED(result));

	XAUDIO2_BUFFER buf{};

	buf.pAudioData = soundDatas_[soundData].buffer.data();
	buf.AudioBytes = static_cast<UINT>(soundDatas_[soundData].buffer.size());
	buf.Flags = XAUDIO2_END_OF_STREAM;

	result = sorce.pSourceVoice->SubmitSourceBuffer(&buf);
	result = sorce.pSourceVoice->Start();
	sorce.deleter();
}

void ManagementAudio::Release() {
	voices_.deleter();
	xAudio2.Reset();
	soundDatas_.clear();
	HRESULT hr = MFShutdown();
	assert(SUCCEEDED(hr));
}