import { useTranslation } from "react-i18next";
import { SwitchRow } from "@/components/common";
import { useAction } from "@/hooks";
import { api } from "@/lib";

/** Discord Rich Presence: the game being played on the player's Discord profile (desktop). */
export function DiscordRow({ enabled }: { enabled: boolean }) {
  const { t } = useTranslation();
  const save = useAction(api.saveDiscord);
  return <SwitchRow title={t("settings.discord")} description={t("settings.discordText")} checked={enabled} onChange={(v) => save.mutate(v)} />;
}
