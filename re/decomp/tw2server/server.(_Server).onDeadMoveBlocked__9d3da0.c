
void func_9d3da0(undefined8 *param_1,undefined8 param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000018;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  while ((int)register0x00000020 - 8U <= *(uint *)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  cVar1 = func_0x009532c0(puStack0000000000000008,&UNK_00cdd092,0xf,&UNK_00cd40fe,7);
  if (cVar1 == '\0') {
    return;
  }
  auVar3 = func_0x004aaba0(*(undefined8 *)(iStack0000000000000018 + 0x1e0),
                           *(undefined8 *)(iStack0000000000000018 + 0x1e8),
                           *(undefined8 *)(iStack0000000000000018 + 0x1f0),&UNK_00cd8353,0xc);
  iVar2 = func_0x004b2c40(*(undefined8 *)(iStack0000000000000018 + 0x1e0),
                          *(undefined8 *)(iStack0000000000000018 + 0x1e8),
                          *(undefined8 *)(iStack0000000000000018 + 0x1f0));
  uStack_40 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000018 + 0x50),
                              *(undefined8 *)(iStack0000000000000018 + 0x58));
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000018 + 0x18));
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab80(auVar3._0_8_,auVar3._8_8_);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab00((double)(iVar2 / 1000000000) +
                              (double)(iVar2 % 1000000000) / 1000000000.0);
  puStack_18 = &UNK_00c415a0;
  auVar3 = func_0x004cc9c0(&UNK_00d54245,0x9f,&puStack_48,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  return;
}


INFO  REPORT: Save succeeded for processed file: /tw2server.exe (HeadlessAnalyzer)  