import { Coffee, Heart } from "lucide-react";
import { useTranslation } from "react-i18next";
import { Row, Section } from "@/components/common";
import { Button } from "@/components/ui";
import { openUrl } from "@/lib";

/** Optional ways to support the project (the same as .github/FUNDING.yml); nothing in the launcher depends on them. */
const LINKS = [
  { name: "GitHub Sponsors", url: "https://github.com/sponsors/PabloVSouza", icon: Heart },
  { name: "Buy Me a Coffee", url: "https://buymeacoffee.com/macboybr", icon: Coffee },
  { name: "lava.top", url: "https://app.lava.top/2529215036", icon: Heart },
];

export function SupportSection() {
  const { t } = useTranslation();
  return (
    <Section title={t("about.support")}>
      <Row title={t("about.supportFree")} description={t("about.supportText")}>
        {LINKS.map(({ name, url, icon: Icon }) => (
          <Button key={name} variant="secondary" onClick={() => void openUrl(url)}>
            <Icon /> {name}
          </Button>
        ))}
      </Row>
    </Section>
  );
}
