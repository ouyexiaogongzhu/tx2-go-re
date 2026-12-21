
void func_8058e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,double param_4,
                undefined8 param_5,undefined8 param_6,undefined4 param_7,undefined8 param_8,
                undefined8 param_9,uint param_10)

{
  dword dVar1;
  dword dVar2;
  sdword sVar3;
  uint uVar4;
  dword extraout_EBX;
  dword extraout_EBX_00;
  int unaff_R14;
  double dVar5;
  double dStack0000000000000028;
  uint uStack0000000000000050;
  undefined4 uStack_24;
  dword dStack_20;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  undefined1 uStack_19;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000050 = param_10;
  dStack0000000000000028 = param_4;
  while ((int)register0x00000020 - 8U <= *(uint *)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  dStack_20 = 0;
  uStack_1c = 0;
  uStack_1b = 0;
  uStack_1a = 0;
  uStack_19 = 0;
  uStack_24 = param_7;
  uStack_18 = param_8;
  uStack_10 = param_9;
  dVar1 = func_0x008056c0(param_3);
  dVar2 = func_0x008056c0(param_1);
  sVar3 = func_0x00805780(param_2);
  dStack_20 = sVar3 << 0x18 |
              (extraout_EBX_00 & 1) << 0x17 |
              (dVar2 & 0x7ff) << 0xc | (extraout_EBX & 1) << 0xb | dVar1 & 0x7ff;
  uStack_1c = (undefined1)((dword)sVar3 >> 8);
  dVar5 = (double)func_0x008055e0(dStack0000000000000028 / 0.02454369260617026);
  uStack_1b = (undefined1)(int)dVar5;
  uStack_1a = func_0x00805860(param_5);
  uStack_19 = func_0x00805860(param_6);
  uVar4 = 0x13;
  if (-1 < (int)uStack0000000000000050) {
    uVar4 = uStack0000000000000050 & 0xff;
  }
  func_7fe440(uVar4,&uStack_24,0xc,0xc,uStack_18,uStack_10);
  return;
}

