# 仕上げ
トップケースとボトムケースを固定し、お好みでキーマップを変更して完成です。

## トップケースとボトムケースの固定
1. USB ポートの向きを合わせてボトムケースをトップケースにはめ込みます。

![トップケースとボトムケースの固定](/images/build-guide/finishing/0.jpg)

::: warning 注意
FPC ケーブルを挟み込まないようご注意ください。
:::

2. 六角穴付き皿ボルト (M3 × 8 mm) で固定します。

![トップケースとボトムケースの固定](/images/build-guide/finishing/1.jpg)

3. 必要に応じて四隅にゴム足を貼り付けます。

![トップケースとボトムケースの固定](/images/build-guide/finishing/2.jpg)

## キーマップの変更
1. Mew40 を USB Type-C ケーブルで PC に接続し、[Vial Web](https://vial.rocks/) を開いてお好みでキーマップを変更します。

![キーマップの変更](/images/build-guide/finishing/3.png)

::: info 情報
OS の設定が JIS 配列になっている場合は、上部メニューの `Keyboard layout > Japanese (QWERTY)` を選択してください。
:::

2. 必要に応じて QMK 設定を変更します。

![キーマップの変更](/images/build-guide/finishing/4.png)

::: info 情報
標準キーマップでは親指周りに Mod-Tap や Layer-Tap を割り当てています。  
これらを素早く入力しようとした際の意図しない挙動を避けるため、`QMK Settings > Tap-Hold` の `Hold On Other Key Press` をオンに、`Quick Tap Term` を 0 にすることをおすすめします。
:::

::: info 情報
これらの設定を済ませたキーマップも用意しています。  
上部メニューの `File > Load saved layout...` から読み込めます。
- [Windows 向けキーマップ](https://github.com/nekobako/Mew40/blob/main/Firmware/Mew40_Windows.vil)
- [macOS 向けキーマップ](https://github.com/nekobako/Mew40/blob/main/Firmware/Mew40_macOS.vil)
:::
