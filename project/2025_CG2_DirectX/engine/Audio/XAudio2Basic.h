#pragma once

#include <xaudio2.h>
#include <cstdint>
#include <memory>
#include <wrl.h>
#include <unordered_map>
#include <fstream>
#include <string>
#include <vector>

#pragma comment(lib, "xaudio2.lib")

//チャンクヘッダ
struct ChunkHeader {
	char id[4];	//チャンク毎のID
	int32_t size;	//チャンクのサイズ
};

//RIFFヘッダチャンク
struct RiffHeader {
	ChunkHeader chunk;	//"RIFF"
	char type[4];	//"WAVE"
};

//FMTチャンク
struct FormatChunk {
	ChunkHeader chunk;	//"fmt"
	WAVEFORMATEX fmt;	//波形フォーマット
};

//音声データ
struct SoundData {
	WAVEFORMATEX wfex;	//波形フォーマット
	std::vector<BYTE> buffer;	//バッファ
	std::string filePath;	//ファイルパス
};

class XAudio2Basic
{
public:
	~XAudio2Basic();

	void Initialize();

	void Update();

	void Finalize();

	SoundData SoundLoadFile(const char* filename);

	void SoundUnload(SoundData* soundData);

	void LoadSound(const std::string& filePath);

	void PlayAudio(const std::string& filePath);

private:
	struct SourceVoiceDeleter {
		void operator()(IXAudio2SourceVoice* voice) const noexcept;
	};
	using SourceVoice = std::unique_ptr<IXAudio2SourceVoice, SourceVoiceDeleter>;

	HRESULT SoundPlayWave(const SoundData& soundData);

	Microsoft::WRL::ComPtr<IXAudio2> xAudio2_;
	IXAudio2MasteringVoice* masterVoice_ = nullptr;
	bool mediaFoundationStarted_ = false;
	std::unordered_map<std::string, SoundData> soundDatas_;
	std::vector<SourceVoice> activeSourceVoices_;

	//サウンドデータの読み込み上限数
	const uint32_t kSoundMax_ = 128;

};

