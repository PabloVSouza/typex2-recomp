import { useTranslation } from "react-i18next";
import { PageHeader, Section } from "@/components/common";
import { Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAppState } from "@/hooks";
import { BuildSettings } from "@/pages/settings/BuildSettings";
import { CommandLineRow } from "@/pages/settings/CommandLineRow";
import { ControlsSettings } from "@/pages/settings/ControlsSettings";
import { DataFolderRow } from "@/pages/settings/DataFolderRow";
import { DiscordRow } from "@/pages/settings/DiscordRow";
import { LanguageRow } from "@/pages/settings/LanguageRow";
import { UpdatesSection } from "@/pages/settings/UpdatesSection";
import { useUi, type SettingsTab } from "@/stores";

/** The launcher's settings, in tabs: General (language, updates, where its data lives, the command
 *  line), Controllers (controls for every game) and, on the desktop, Build (jobs, the NDK). */
export function SettingsPage() {
  const { t } = useTranslation();
  const { data } = useAppState();
  const tab = useUi((u) => u.settingsTab);
  const goSettings = useUi((u) => u.goSettings);
  if (!data) return null;
  // the Android app plays games built elsewhere: nothing to build, no command line
  const desktop = data.os !== "android";
  const tabs: SettingsTab[] = desktop ? ["general", "controls", "build"] : ["general", "controls"];
  const current = tabs.includes(tab) ? tab : "general";
  return (
    <>
      <PageHeader
        kicker={t("nav.settings")}
        title={t("settings.title")}
        actions={
          <Tabs value={current} onValueChange={(v) => goSettings(v as SettingsTab)}>
            <TabsList>
              {tabs.map((s) => (
                <TabsTrigger key={s} value={s}>{t(`settings.tabs.${s}`)}</TabsTrigger>
              ))}
            </TabsList>
          </Tabs>
        }
      />
      {current === "general" && (
        <div className="space-y-6">
          <Section title={t("about.settings")}>
            <LanguageRow language={data.language} />
            {desktop && <DiscordRow enabled={data.discord} />}
          </Section>
          <UpdatesSection version={data.version} automatic={data.check_updates} />
          <Section title={t("settings.storage")}>
            <DataFolderRow data={data} />
            {desktop && <CommandLineRow />}
          </Section>
        </div>
      )}
      {current === "controls" && <ControlsSettings />}
      {current === "build" && desktop && <BuildSettings key={`${data.ndk}\n${data.jobs}`} ndk={data.ndk} jobs={data.jobs} />}
    </>
  );
}
