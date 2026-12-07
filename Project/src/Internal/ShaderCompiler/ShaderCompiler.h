#pragma once
#include <Windows.h>
#include <string>
#include <wrl.h>
#include <dxcapi.h>

class ShaderCompiler{
	void LoadingFile(const std::wstring& filePath, const wchar_t* profile, Microsoft::WRL::ComPtr<IDxcBlobEncoding>& shaderSource, DxcBuffer& shaderSourceBuffer);
	void Compiling(const std::wstring& filePath, const wchar_t* profile, DxcBuffer& shaderSourceBuffer, Microsoft::WRL::ComPtr<IDxcResult>& shaderResult);
	void CheckingError(Microsoft::WRL::ComPtr<IDxcResult>& shaderResult, Microsoft::WRL::ComPtr<IDxcBlobUtf8>& shaderError);
	void ReturnResult(const std::wstring& filePath, const wchar_t* profile, Microsoft::WRL::ComPtr<IDxcResult>& shaderResult, Microsoft::WRL::ComPtr<IDxcBlob>& shaderBlob, Microsoft::WRL::ComPtr<IDxcBlobEncoding>& shaderSource);
	void GenerateInstance();
	void SettingHandler();

	Microsoft::WRL::ComPtr<IDxcUtils> dxcUtils_;
	Microsoft::WRL::ComPtr<IDxcCompiler3> dxcCompiler_;
	Microsoft::WRL::ComPtr<IDxcIncludeHandler> includeHandler_;

public:
	void Release();
	Microsoft::WRL::ComPtr<IDxcBlob> CompileShader(const std::wstring& filePath, const wchar_t* profile);
	void Initialize();
};

