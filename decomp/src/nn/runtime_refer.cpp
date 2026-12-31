extern "C" {
void __nnDetailNintendoSdkRuntimeObjectFile();
void __nnDetailNintendoSdkNsoFile(); // in another module

void __nnDetailNintendoSdkRuntimeObjectFileRefer() { __nnDetailNintendoSdkRuntimeObjectFile(); }
void __nnDetailNintendoSdkNsoFileRefer() { __nnDetailNintendoSdkNsoFile(); }
}
