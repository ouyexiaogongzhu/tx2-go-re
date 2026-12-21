
uint func_9cfde0(int param_1,int param_2)

{
  code *pcVar1;
  uint uVar2;
  int iVar3;
  int iStack0000000000000008;
  
  if (param_2 < 9) {
    return 0;
  }
  if (param_2 == 9) {
    return (uint)*(dword *)(param_1 + 4);
  }
  if (param_2 != 0xd) {
    return 0;
  }
  uVar2 = 0;
  iVar3 = 7;
  while( true ) {
    if (iVar3 < 0) {
      return uVar2;
    }
    if (0xc < iVar3 + 4U) break;
    uVar2 = uVar2 << 8 | (uint)*(byte *)(iVar3 + 4 + param_1);
    iVar3 = iVar3 + -1;
  }
  iStack0000000000000008 = param_1;
  func_0x00465340(iVar3 + 4U,0xd,0xd);
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

