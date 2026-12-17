import { useTranslation } from "react-i18next";
import { Tabs, TabsList, TabsTrigger } from "@/components/ui";

/** Player 1 or 2, for the controls that differ between them. Player 2 plays on the second
 *  controller or on the keyboard's player 2 keys: their layout applies to both. */
export function PlayerTabs({ player, onChange }: { player: number; onChange: (player: number) => void }) {
  const { t } = useTranslation();
  return (
    <div className="flex flex-wrap items-center gap-x-4 gap-y-1 px-5 pb-1 pt-1">
      <Tabs value={String(player)} onValueChange={(v) => onChange(Number(v))}>
        <TabsList>
          <TabsTrigger value="0">{t("game.keyboard.player", { n: 1 })}</TabsTrigger>
          <TabsTrigger value="1">{t("game.keyboard.player", { n: 2 })}</TabsTrigger>
        </TabsList>
      </Tabs>
      <span className="text-xs text-muted-foreground">{player ? t("controls.player2Text") : t("controls.player1Text")}</span>
    </div>
  );
}
