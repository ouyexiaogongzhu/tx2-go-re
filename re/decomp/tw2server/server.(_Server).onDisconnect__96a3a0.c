
void func_96a3a0(undefined8 *param_1,int param_2,int param_3)

{
  char cVar1;
  int unaff_R14;
  undefined1 auVar2 [16];
  undefined1 uStack0000000000000000;
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_10 = func_0x0040ab00(*(undefined8 *)(param_3 + 0x18));
  puStack_18 = &UNK_00c42360;
  auVar2 = func_0x004cc9c0(&UNK_00d3e025,0x69,&puStack_18,1,1);
  func_0x00530e00(*puStack0000000000000008,auVar2._0_8_,auVar2._8_8_);
  cVar1 = func_0x00980620(puStack0000000000000008,iStack0000000000000010,&UNK_00cf2ef2,0x1a);
  if (cVar1 == '\0') {
    func_0x00530e00(*puStack0000000000000008,&UNK_00d10058,0x31);
  }
  func_0x00b4d760(puStack0000000000000008,iStack0000000000000010,
                  *(undefined8 *)(iStack0000000000000010 + 0x48),
                  *(undefined8 *)(iStack0000000000000010 + 0x50),&UNK_00d0147b,0x24);
  if (*(int *)(iStack0000000000000010 + 200) != 0) {
    func_0x00af6200(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0));
  }
  return;
}

