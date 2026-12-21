
void func_80f760(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000020;
  
  uStack0000000000000010 = param_3;
  uStack0000000000000020 = param_5;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_80f800();
  return;
}


INFO  REPORT: Save succeeded for processed file: /tw2server.exe (HeadlessAnalyzer)  