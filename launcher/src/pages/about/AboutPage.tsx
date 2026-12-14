import { ScrollText } from "lucide-react";
import { useTranslation } from "react-i18next";
import { PageHeader, Row, Section } from "@/components/common";
import { Button } from "@/components/ui";
import { useAppState } from "@/hooks";
import { openUrl } from "@/lib";
import { CommandLineRow } from "@/pages/about/CommandLineRow";
import { DataFolderRow } from "@/pages/about/DataFolderRow";
import { LanguageRow } from "@/pages/about/LanguageRow";
import { SupportSection } from "@/pages/about/SupportSection";
import { UpdatesSection } from "@/pages/about/UpdatesSection";

/** the project's rules on piracy, for forks and other projects (docs/Policy.md) */
const POLICY = "https://github.com/PabloVSouza/typex2-recomp/blob/main/docs/Policy.md";

export function AboutPage() {
  const { t } = useTranslation();
  const { data } = useAppState();
  if (!data) return null;
  const kit = data.kit ? `${data.kit.kind === "bundled" ? t("about.kitBundled") : t("about.kitCheckout")}: ${data.kit.source}` : t("about.kitMissing");
  return (
    <>
      <PageHeader kicker={t("nav.about")} title="Type X Recomp" description={t("about.description")} />
      <Section title={t("about.settings")}>
        <LanguageRow language={data.language} />
      </Section>
      <UpdatesSection version={data.version} automatic={data.check_updates} />
      <Section title={t("about.noFiles")}>
        <Row title={t("about.yours")} description={t("about.yoursText")} />
        <Row title={t("about.piracy")} description={t("about.piracyText")}>
          <Button variant="secondary" onClick={() => void openUrl(POLICY)}>
            <ScrollText /> {t("about.policy")}
          </Button>
        </Row>
      </Section>
      <SupportSection />
      <Section title={t("about.installation")}>
        <Row title={t("about.launcher")} description={`${data.version} · ${data.os} ${data.arch}`} />
        <Row title={t("about.kit")} description={kit} />
        <DataFolderRow data={data} />
        <CommandLineRow />
      </Section>
    </>
  );
}
